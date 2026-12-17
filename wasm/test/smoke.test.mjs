// End-to-end test of the WebAssembly package (64-bit WebAssembly), run with Node.js 24 or later:
//   node --test wasm/test/smoke.test.mjs  (OOR_DIST=<build>/dist, by default build/wasm/dist)
//
// It drives the package as a web application would: files put in the in-memory file system, a model read and queried,
// results made in JavaScript, written to an archive and read back, written to an Excel workbook, and query
// tables written to HDF5.

import assert from "node:assert/strict";
import path from "node:path";
import { test } from "./helpers/fast-test.mjs";
import { fileURLToPath, pathToFileURL } from "node:url";

const here = path.dirname(fileURLToPath(import.meta.url));
const dist = process.env.OOR_DIST ?? path.join(here, "..", "..", "build", "wasm", "dist");
const { loadOoModel, loadOorReader, OoModel, OorReader } = await import(pathToFileURL(path.join(dist, "index.js")).href);
const oor = await loadOoModel();

// A plate of two four-node shells on six nodes, written for this test (a model file, docs/model-format.md).
const PLATE = `[executive]
SolutionSequence;101
[case]
SubcaseStart;1
DisplacementOutput;All
[model]
Node;1;;0.;0.;0.
Node;2;;1.;0.;0.
Node;3;;2.;0.;0.
Node;4;;0.;1.;0.
Node;5;;1.;1.;0.
Node;6;;2.;1.;0.
ShellQuad4;10;1;1;2;5;4
ShellQuad4;11;1;2;3;6;5
ShellProp;1;1;0.1
IsoMat;1;70000.;;0.33;2.7E-9
`;

// The displacements of the plate (static, subcase 1), as a solver would hand them over: (1 step, 6 rows, 6 components).
function plateDisplacements() {
  const values = new Float64Array(6 * 6);
  const t3 = [0, 1.0e-3, 3.0e-3, 0, 1.2e-3, 3.5e-3];
  t3.forEach((value, row) => (values[row * 6 + 2] = value));
  return { kind: "displacements", subcase: 1, ids: [1, 2, 3, 4, 5, 6], values, title: "PLATE" };
}

test("the module loads and gives its version", () => {
  assert.equal(loadOoModel, loadOorReader);
  assert.equal(OoModel, OorReader);
  assert.ok(oor instanceof OoModel);
  assert.match(oor.version(), /^\d+\.\d+\.\d+$/);
});

test("a model is read, counted, queried and written", () => {
  oor.writeFile("/work/plate.oos", PLATE);
  const deck = oor.readModel("/work/plate.oos");
  assert.equal(deck.cardCounts().Node, 6);
  assert.equal(deck.cardCounts().ShellQuad4, 2); // card types by their neutral names
  assert.deepEqual(deck.diagnostics(), []);

  const nodes = oor.runQuery("nodesTable", { deck });
  assert.equal(nodes.rowCount(), 6);
  assert.equal(nodes.column("x").values[2], 2.0);

  const elements = oor.runQuery("elementsTable", { deck, args: { columns: ["elementId", "type", "nodes"] } });
  const connectivity = elements.column("nodes");
  assert.equal(connectivity.kind, "numberList");
  assert.deepEqual(Array.from(connectivity.offsets), [0, 4, 8]);
  assert.deepEqual(elements.column("type").values, ["ShellQuad4", "ShellQuad4"]);

  assert.deepEqual(deck.writeModel("/work/plate_copy.oos"), []);
  assert.match(oor.readFile("/work/plate_copy.oos", { encoding: "utf8" }), /^Node;1;/m);
  deck.delete();
});

test("a model path always holds model records", () => {
  oor.writeFile("/work/plate.oos", PLATE);
  const deck = oor.readModel("/work/plate.oos");
  assert.deepEqual(deck.diagnostics(), []);
  const text = deck.toModelText();
  assert.match(text, /^\[model\]$/m);
  assert.match(text, /^ShellQuad4;/m);
  assert.deepEqual(deck.writeModel("/work/again.oos"), []);
  assert.equal(oor.readFile("/work/again.oos", { encoding: "utf8" }), text);
  const model = oor.readModel("/work/again.oos");
  assert.deepEqual(model.diagnostics(), []);
  assert.deepEqual(model.cardCounts(), deck.cardCounts());
  assert.equal(model.toModelText(), text);
  assert.deepEqual(model.writeModel("/work/again.txt"), []);
  assert.equal(oor.readFile("/work/again.txt", { encoding: "utf8" }), text);
  assert.equal(oor.readModel("/work/again.txt").toModelText(), text);
  oor.writeFile("/work/bad.oos", "[model]\nNode;1;;0.;0.;0.;0;0;0;9\n");
  assert.equal(oor.readModel("/work/bad.oos").diagnostics()[0].severity, "error");
  model.delete();
  deck.delete();
});

test("results made in JavaScript are attached, archived, read back and written to a workbook", () => {
  oor.writeFile("/work/plate.oos", PLATE);
  const deck = oor.readModel("/work/plate.oos");
  const results = oor.createResults([plateDisplacements()], "plate");
  assert.equal(results.format(), "memory");

  const tables = results.tables();
  assert.equal(tables.length, 1);
  assert.equal(tables[0].kind, "displacements");
  assert.equal(tables[0].analysis, "static");
  const values = results.read(0, { components: ["t3"], ids: [6] });
  assert.deepEqual(values.shape, [1, 1, 1]);
  assert.ok(Math.abs(values.values[0] - 3.5e-3) < 1e-12);

  results.attach(deck, false);
  const maximum = oor.runQuery("maxDisplacement", { deck, results });
  assert.ok(maximum.rowCount() >= 1);

  const report = results.writeArchive("/work/plate.ooh5", { title: "PLATE" });
  assert.equal(report.finished, true);
  assert.deepEqual(report.skipped, []);
  const archive = oor.openResults("/work/plate.ooh5");
  assert.equal(archive.format(), "archive");
  assert.equal(archive.metadata().title, "PLATE");
  assert.equal(archive.read(0).values.length, 36);
  assert.equal(archive.hasModel(), true);
  const embedded = archive.model();
  assert.equal(embedded.toModelText(), deck.toModelText());
  assert.equal(embedded.nodes[6].xyz[0], 2);
  assert.equal(oor.readModel("/work/plate.ooh5").toModelText(), deck.toModelText());
  const unopenedModel = oor.openResults("/work/plate.ooh5");
  unopenedModel.writeArchive("/work/copied.ooh5");
  assert.equal(oor.readModel("/work/copied.ooh5").toModelText(), deck.toModelText());

  const workbook = archive.writeXlsx("/work/plate.xlsx", { title: "PLATE" });
  assert.equal(workbook.finished, true);
  assert.equal(workbook.written.length, 1);
  const bytes = oor.readFile("/work/plate.xlsx");
  assert.equal(bytes.length, workbook.bytes);
  assert.deepEqual(Array.from(bytes.slice(0, 2)), [0x50, 0x4b]); // "PK": a ZIP container

  // a single precision table stays single precision; a wrong table is refused with the reason
  const single = oor.createResults([{ ...plateDisplacements(), values: new Float32Array(36) }]);
  assert.equal(single.tables()[0].valueType, "float32");
  assert.throws(() => oor.createResults([{ kind: "displacements", ids: [1], values: [1, 2] }]), /bytes|values/);
  assert.throws(() => oor.createResults([{ kind: "nonsense", ids: [1], values: [] }]), /not a kind of result/);

  assert.throws(() => oor.openResults("/work/missing.ooh5"), /no such file/);
  assert.throws(() => oor.openResults("/work/plate.oos"), /not a results archive/);
  assert.throws(() => results.read(5), /no result table 5/);
});

test("a native archive can hold a model alone, and result-only archives remain supported", () => {
  oor.writeFile("/work/model-only.oos", PLATE);
  const deck = oor.readModel("/work/model-only.oos");
  assert.equal(deck.writeArchive("/work/model-only.ooh5").finished, true);
  const archive = oor.openResults("/work/model-only.ooh5");
  assert.equal(archive.hasModel(), true);
  assert.equal(archive.tables().length, 0);
  assert.equal(archive.model().toModelText(), deck.toModelText());
  const results = oor.createResults([plateDisplacements()]);
  results.writeArchive("/work/results-only.ooh5");
  const back = oor.openResults("/work/results-only.ooh5");
  assert.equal(back.hasModel(), false);
  assert.equal(back.model(), null);
  assert.throws(() => oor.readModel("/work/results-only.ooh5"), /contains no model/);
});

test("query tables are written to HDF5 and the catalogue is listed", () => {
  oor.writeFile("/work/plate.oos", PLATE);
  const deck = oor.readModel("/work/plate.oos");
  const nodes = oor.runQuery("nodesTable", { deck });
  oor.writeQueryTables("/work/outputs.h5", [{ name: "nodes", table: nodes }]);
  const bytes = oor.readFile("/work/outputs.h5");
  assert.deepEqual(Array.from(bytes.slice(1, 4)), [72, 68, 70]); // "HDF"
  assert.ok(nodes.toCsv().startsWith("nodeId,"));

  const catalogue = oor.queryCatalogue();
  assert.ok(catalogue.length > 100);
  assert.ok(catalogue.some((query) => query.name === "elementsTable"));
  assert.throws(() => oor.runQuery("nodesTable", { deck, args: { nonsense: 1 } }), /nonsense/);
});

test("cards are read by ID, edited in place, added and removed", () => {
  oor.writeFile("/work/plate.oos", PLATE);
  const deck = oor.readModel("/work/plate.oos");

  // read by ID
  const node = deck.nodes[3];
  assert.equal(node.type, "Node");
  assert.deepEqual(Array.from(node.xyz), [2, 0, 0]);
  assert.deepEqual(Array.from(node.xyzGlobal), [2, 0, 0]);
  assert.equal(deck.nodes[99], undefined);
  assert.deepEqual(deck.nodes.ids(), [1, 2, 3, 4, 5, 6]);
  const quad = deck.elements[11];
  assert.equal(quad.type, "ShellQuad4");
  assert.deepEqual(Array.from(quad.nodes), [2, 3, 6, 5]);
  assert.equal(deck.properties[1].thickness, 0.1);
  assert.equal(deck.cardById("IsoMat", 1).type, "IsoMat");
  assert.equal(deck.cardFields("nodes", 3)[0], "3");

  // edit in place: the card stays between Node 2 and Node 4
  deck.setCardField("nodes", 3, 3, "2.5");
  assert.deepEqual(Array.from(deck.nodes[3].xyz), [2.5, 0, 0]);
  const text = deck.toModelText();
  assert.ok(text.indexOf("Node;3;") < text.indexOf("Node;4;"));
  deck.replaceCard("ShellProp", 1, "ShellProp;1;1;0.25");
  assert.equal(deck.properties[1].thickness, 0.25);
  assert.throws(() => deck.setCardField("nodes", 3, 3, "abc"), /cannot be read/);
  assert.throws(() => deck.setCardField("nodes", 3, 1, "4"), /already used/);
  assert.deepEqual(Array.from(deck.nodes[3].xyz), [2.5, 0, 0]);

  // assign a field by its name
  deck.properties[1].thickness = 2;
  assert.equal(deck.properties[1].thickness, 2);
  const point = deck.nodes[3];
  point.position2 = 0.5;
  assert.deepEqual(Array.from(point.xyz), [2.5, 0.5, 0]); // the card object is read again
  assert.equal(deck.cardFieldNames("ShellProp", 1)[2].name, "thickness");
  assert.throws(() => {
    deck.properties[1].depth = 1;
  }, /its named fields are id, membraneMatId, thickness/);
  assert.throws(() => {
    point.xyz = [0, 0, 0];
  }, /one by one/);

  // add and remove
  const added = deck.addCards("Node;7;;3.;0.;0.\nNode;8;;3.;1.;0.\nShellQuad4;12;1;3;7;8;6");
  assert.deepEqual(added.map((card) => `${card.type} ${card.id}`), ["Node 7", "Node 8", "ShellQuad4 12"]);
  assert.equal(deck.elements[12].type, "ShellQuad4");
  assert.throws(() => deck.addCards("Node;9;;4.;0.;0.\nNode;1;;5.;0.;0."), /already used/);
  assert.equal(deck.nodes[9], undefined);
  assert.equal(deck.removeCard("elements", 12), true);
  assert.equal(deck.elements[12], undefined);
  deck.delete();
});

// The static aeroelastic cards a solver reads beside the trim: the selections of a subcase are columns of the
// subcases table, and the fields of the cards columns of their card tables.
test("the aeroelastic selections of a subcase and the fields of their cards are columns of the tables", () => {
  oor.writeFile("/work/aero-tables.oos", ["[executive]", "SolutionSequence;144", "[case]", "SubcaseStart;1",
    "DivergenceSelection;7", "ControlScheduleSelection;40", "[model]", "AeroDivergence;7;2;0.;0.3",
    "AeroControlSchedule;40;80;31;;32", "AeroFactorList;31;0.;0.1", "AeroFactorList;32;0.;0.2",
    "AeroControlVector;95;Camber;2.", "AeroDownwash;0.3;Asymmetric;Asymmetric;95;WCAMB",
    "AeroForceVector;0.3;Asymmetric;Asymmetric;95;Structure;9;;PerDynamicPressure",
    "AeroPressureVector;0.3;Symmetric;Antisymmetric;95;PCAMB", ""].join("\n"));
  const deck = oor.readModel("/work/aero-tables.oos");
  const tables = [];
  const valuesOf = (table, name) => Array.from(table.column(name).values);
  const cardTable = (card) => { tables.push(oor.cardTable(deck, card, null)); return tables.at(-1); };
  try {
    tables.push(oor.runQuery("subcasesTable", { deck }));
    assert.deepEqual(valuesOf(tables[0], "divergenceSelection"), [7]);
    assert.deepEqual(valuesOf(tables[0], "controlScheduleSelection"), [40]);
    const divergence = cardTable("AeroDivergence");
    assert.deepEqual(valuesOf(divergence, "rootCount"), [2]);
    assert.deepEqual(valuesOf(divergence, "machNumbers"), [0, 0.3]);
    const schedule = cardTable("AeroControlSchedule");
    // A blank list is 0: this schedule has no list of Mach numbers.
    assert.deepEqual(["controlSurfaceId", "angleOfAttackListId", "machListId", "scheduleListId"]
      .map((name) => valuesOf(schedule, name)[0]), [80, 31, 0, 32]);
    const vector = cardTable("AeroControlVector");
    assert.deepEqual([valuesOf(vector, "labels"), valuesOf(vector, "values")], [["Camber"], [2]]);
    const downwash = cardTable("AeroDownwash");
    assert.deepEqual(["controlVectorId", "machNumber", "symmetricXz", "symmetricXy", "matrixName"]
      .map((name) => valuesOf(downwash, name)[0]), [95, 0.3, "Asymmetric", "Asymmetric", "WCAMB"]);
    const force = cardTable("AeroForceVector");
    assert.deepEqual(["mesh", "loadSetId", "matrixName", "perUnitPressure"].map((name) => valuesOf(force, name)[0]),
      ["Structure", 9, "", 1]);
    const pressure = cardTable("AeroPressureVector");
    assert.deepEqual(["symmetricXz", "symmetricXy", "matrixName"].map((name) => valuesOf(pressure, name)[0]),
      ["Symmetric", "Antisymmetric", "PCAMB"]);
  } finally {
    for (const table of tables) table.delete();
    deck.delete();
  }
});

// The monitor points with what each one sums, resolved for a solver: the boxes of the lists of a component, the
// panels of a component given by its panels, the grid points of a structural one, a union, and the sets of a node
// force monitor.
test("the monitor points table gives each point with the boxes, panels, grid points and elements it sums", () => {
  oor.writeFile("/work/monitor-points.oos", ["[executive]", "SolutionSequence;144", "[case]", "SubcaseStart;1",
    "[model]", "AeroBoxList;26;103;107", "AeroBoxList;27;100;Through;102", "IdList;51;1;2;3",
    "IdList;61;1;2", "IdList;62;11;12", "AeroComponent;PANEL;AeroPanels;100",
    "AeroComponent;AFT;AeroBoxList;26", "AeroComponent;FORE;AeroBoxList;27", "AeroComponentUnion;BOTH;AFT;FORE",
    "AeroComponent;WING;IdList;51", "MonitorIntegratedLoad;MPANEL;the panel;123456;PANEL;0;0.;0.;0.",
    "MonitorIntegratedLoad;MBOTH;both lists;35;BOTH;0;1.;2.;3.",
    "MonitorIntegratedLoad;MWING;the structure;123456;WING;0;0.;0.;0.",
    "MonitorIntegratedLoad;LOST;no such component;123456;NOWHERE;0;0.;0.;0.",
    "MonitorNodeForceSum;ROOT;the root;123456;61;62;0;0.;0.;0.;S", ""].join("\n"));
  const deck = oor.readModel("/work/monitor-points.oos");
  const table = oor.runQuery("aeroMonitorPointsTable", { deck });
  try {
    const values = (name) => Array.from(table.column(name).values);
    const list = (name, row) => {
      const column = table.column(name);
      return Array.from(column.values.slice(Number(column.offsets[row]), Number(column.offsets[row + 1])));
    };
    assert.deepEqual(values("name"), ["MPANEL", "MBOTH", "MWING", "LOST", "ROOT"]);
    assert.deepEqual(values("kind"), ["integratedLoad1", "integratedLoad1", "integratedLoad1", "integratedLoad1",
      "nodeForceSum3"]);
    assert.deepEqual(values("isAerodynamic").map(Boolean), [true, true, false, false, false]);
    assert.deepEqual(values("isResolved").map(Boolean), [true, true, true, false, true]);
    assert.deepEqual(list("panelIds", 0), [100]);
    assert.deepEqual(list("ids", 1), [100, 101, 102, 103, 107]); // the union, distinct and in increasing order
    assert.deepEqual(list("ids", 2), [1, 2, 3]);
    assert.deepEqual([list("ids", 4), list("elementIds", 4)], [[1, 2], [11, 12]]);
    assert.deepEqual([values("outputAxes")[1], values("x")[1], values("y")[1], values("z")[1]], [35, 1, 2, 3]);
    assert.equal(values("excludedForces")[4], "S");
    // The sets of the node force monitor, null on the other rows.
    assert.deepEqual([values("nodeSetId")[4], values("elementSetId")[4]], [61, 62]);
    assert.deepEqual(Array.from(table.column("nodeSetId").valid), [0, 0, 0, 0, 1]);
    // The columns of the displacement and strip points are null on these rows.
    assert.deepEqual(Array.from(table.column("sampledComponents").valid), [0, 0, 0, 0, 0]);
    assert.deepEqual(Array.from(table.column("momentChordFraction").valid), [0, 0, 0, 0, 0]);
  } finally { table.delete(); deck.delete(); }
});

// A displacement point follows a component given as the integrated loads' are, through the components of its grid
// points that it samples (INDDOF, 123 when blank); a strip coefficient point lists the AeroLiftingPanel panels whose
// strips it gives, or every one of them for ALL, and its moment reference on the chord (a quarter when blank).
test("the monitor points table gives the displacement and strip coefficient points with what they follow", () => {
  oor.writeFile("/work/monitor-displacements.oos", ["[executive]", "SolutionSequence;144", "[case]",
    "SubcaseStart;1", "[model]", "AeroLiftingPanelProp;10", "AeroLiftingPanel;100;10;;2;2;;;1;0.;0.;0.;1.;0.;1.;0.;1.",
    "AeroLiftingPanel;200;10;;2;2;;;1;0.;2.;0.;1.;0.;3.;0.;1.", "IdList;51;1;2;3",
    "AeroComponent;WING;IdList;51", "AeroComponent;PANEL;AeroPanels;100",
    "MonitorDisplacement;TIP;the tip;35;WING;0;1.;2.;0.;;1236",
    "MonitorDisplacement;BOXES;the boxes;3;PANEL;0;0.5;0.5;0.",
    "MonitorDisplacement;LOST;no such component;3;NOWHERE;0;0.;0.;0.",
    "MonitorChordNormalCoeffs;EVERY;every strip;;All", "MonitorChordNormalCoeffs;OUTER;the outer panel;0.5;200",
    "MonitorChordNormalCoeffs;WRONG;no such panel;0.25;300", ""].join("\n"));
  const deck = oor.readModel("/work/monitor-displacements.oos");
  const table = oor.runQuery("aeroMonitorPointsTable", { deck });
  try {
    const values = (name) => Array.from(table.column(name).values);
    const list = (name, row) => {
      const column = table.column(name);
      return Array.from(column.values.slice(Number(column.offsets[row]), Number(column.offsets[row + 1])));
    };
    assert.deepEqual(values("name"), ["TIP", "BOXES", "LOST", "EVERY", "OUTER", "WRONG"]);
    assert.deepEqual(values("kind"), ["displacement", "displacement", "displacement", "chordNormalCoeffs",
      "chordNormalCoeffs", "chordNormalCoeffs"]);
    assert.deepEqual(values("isAerodynamic").map(Boolean), [false, true, false, true, true, true]);
    assert.deepEqual(values("isResolved").map(Boolean), [true, true, false, true, true, false]);
    assert.deepEqual(list("ids", 0), [1, 2, 3]);
    assert.deepEqual([list("panelIds", 1), list("panelIds", 3), list("panelIds", 4)], [[100], [100, 200], [200]]);
    assert.deepEqual([values("outputAxes")[0], values("x")[0], values("y")[0]], [35, 1, 2]);
    const sampled = table.column("sampledComponents");
    assert.deepEqual([Array.from(sampled.values.slice(0, 3)), Array.from(sampled.valid)],
      [[1236, 123, 123], [1, 1, 1, 0, 0, 0]]);
    const fraction = table.column("momentChordFraction");
    assert.deepEqual([Array.from(fraction.values.slice(3)), Array.from(fraction.valid)],
      [[0.25, 0.5, 0.25], [0, 0, 0, 1, 1, 1]]);
  } finally { table.delete(); deck.delete(); }
});

// The structural grid points of each component of a control surface, from the AeroControlSurfaceNodes cards of its
// label (whatever the case): none without a card, and no count when a list a card names does not exist.
test("the control surfaces table gives the structural grid points of each component of a surface", () => {
  oor.writeFile("/work/surface-nodes.oos", ["[executive]", "SolutionSequence;144", "[case]", "SubcaseStart;1",
    "[model]", "RectFrameByPoints;7;;0.75;0.;0.;0.75;0.;1.;1.75;0.;0.", "AeroBoxList;26;103;107", "AeroBoxList;27;100;101",
    "IdList;61;11;12;13", "IdList;62;21;22", "AeroControlSurface;1;Flap;7;26;7;27",
    "AeroControlSurface;2;Tab;7;26", "AeroControlSurface;3;Slat;7;27", "AeroControlSurfaceNodes;5;FLAP;61;62",
    "AeroControlSurfaceNodes;6;Slat;99", ""].join("\n"));
  const deck = oor.readModel("/work/surface-nodes.oos");
  assert.deepEqual(deck.diagnostics().filter((diagnostic) => diagnostic.severity === "error"), []);
  const table = oor.runQuery("controlSurfacesTable", { deck });
  try {
    const list = (name, row) => {
      const column = table.column(name);
      return Array.from(column.values.slice(Number(column.offsets[row]), Number(column.offsets[row + 1])));
    };
    assert.deepEqual([list("structureNodes1", 0), list("structureNodes2", 0)], [[11, 12, 13], [21, 22]]);
    assert.deepEqual([list("structureNodes1", 1), list("structureNodes2", 1)], [[], []]);
    const count = table.column("structureNodeCount");
    assert.deepEqual([Array.from(count.values.slice(0, 2), Number), Array.from(count.valid)], [[5, 0], [1, 1, 0]]);
  } finally { table.delete(); deck.delete(); }
});

test("the forms of a record give its fields in the order a model file writes them", () => {
  const [material] = oor.cardRecordForms("IsoMat");
  assert.deepEqual(material.fields.slice(0, 4), ["id", "youngsModulus", "shearModulus", "poissonRatio"]);
  const forms = oor.cardRecordForms("BeamProp");
  assert.equal(forms.length, 2);
  for (const form of forms) assert.ok(form.sections.length > 0);
  const [average] = oor.cardRecordForms("RigidInterpolation");
  assert.deepEqual(average.groups,
    [{ name: "terms", fields: ["weight", "components"], count: "given", list: ["node"] }]);
  assert.deepEqual(average.sectionForms[0],
    { key: "DependentDofs", fields: [], list: ["dependentNode", "dependentComponents"] });
  assert.equal(oor.cardRecordForms("CompProp")[0].groups[0].count, null);
  assert.throws(() => oor.cardRecordForms("NoSuchCard"));
});

test("the former name of a card is read as the current one", () => {
  oor.writeFile("/work/former.oos", ["[model]", "RectFrame2;7;;0.;0.;0.;0.;0.;1.;1.;0.;0.", ""].join("\n"));
  const deck = oor.readModel("/work/former.oos");
  const table = oor.cardTable(deck, "RectFrame2", ["id"]);
  try {
    assert.equal(deck.cardCounts().RectFrameByPoints, 1);
    assert.deepEqual(Array.from(table.column("id").values), [7]);
    assert.deepEqual(deck.diagnostics().map((diagnostic) => diagnostic.code), ["card.former-name"]);
  } finally { table.delete(); deck.delete(); }
});
