// Checks of the crack tip, seam, slot and spring cards: CrackTip2D, CrackTip3D, CrackTip2DProp, CrackTip3DProp, Seam,
// SeamProp, AcousticSlot3, AcousticSlot4, SpringOffsetExplicit and ConnectorSearchParams. Per card: the fields in their
// format positions, the forms and the defaults, the references the card lists, the renumbering of the ID
// spaces it owns, the refused values and the round trip through a model file. The other cards (UserDefined8Attributes,
// UserDefined9Attributes, AcousticSlotControl, AcousticSlotSurfacePoint, SpringOffsetProp) are not needed: a reference
// to one is simply unresolved, and the tests that care read the references through a visitor.

#include "oor/model/cards/elements/acousticSlot3/AcousticSlot3Table.hpp"
#include "oor/model/cards/elements/acousticSlot4/AcousticSlot4Table.hpp"
#include "oor/model/cards/elements/connectorSearchParams/ConnectorSearchParamsCatalogue.hpp"
#include "oor/model/cards/elements/connectorSearchParams/ConnectorSearchParamsTable.hpp"
#include "oor/model/cards/elements/crackTip2D/CrackTip2DTable.hpp"
#include "oor/model/cards/elements/crackTip2DProp/CrackTip2DPropTable.hpp"
#include "oor/model/cards/elements/crackTip3D/CrackTip3DTable.hpp"
#include "oor/model/cards/elements/crackTip3DProp/CrackTip3DPropTable.hpp"
#include "oor/model/cards/elements/seam/SeamTable.hpp"
#include "oor/model/cards/elements/seamProp/SeamPropTable.hpp"
#include "oor/model/cards/elements/springOffsetExplicit/SpringOffsetExplicitTable.hpp"
#include "support/ExplicitTestSupport.hpp"
#include "support/SlotRecord.hpp"

#include <catch2/catch_test_macros.hpp>

#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <utility>
#include <variant>
#include <vector>

using namespace oor;
using namespace oor::model;
using namespace oor::testing;

namespace
{

// The record of a card from the text of each of its slots (slot 1 first). Slots blank at the end are left out.
std::string freeCard(const std::string& name, std::vector<std::string> fields)
{
    while (!fields.empty() && fields.back().empty())
        fields.pop_back();
    return slotRecord(name, fields);
}

// The grid points of a crack tip element, each as (node number, ID).
using GridPoints = std::vector<std::pair<int, int>>;

// The grid points node`first` to node`last`, each with an ID that is its node number plus `shift`.
GridPoints run(int first, int last, int shift = 0)
{
    GridPoints points;
    for (int number = first; number <= last; ++number)
        points.emplace_back(number, number + shift);
    return points;
}

GridPoints joined(GridPoints first, const GridPoints& second)
{
    first.insert(first.end(), second.begin(), second.end());
    return first;
}

// A CrackTip2D or a CrackTip3D record: id and propId, then the grid points by their node numbers (node1 is slot 3),
// blank where the list does not give one. `slots` is 18 or 64.
std::string crackCard(const std::string& name, std::size_t slots, int eid, int pid, const GridPoints& points)
{
    std::vector<std::string> fields(slots + 2);
    fields[0] = std::to_string(eid);
    fields[1] = std::to_string(pid);
    for (const auto& [number, id] : points)
        fields[static_cast<std::size_t>(number) + 1] = std::to_string(id);
    return freeCard(name, fields);
}

std::string crackTip2D(int eid, const GridPoints& points)
{
    return crackCard("CrackTip2D", 18, eid, 96501, points);
}

std::string crackTip3D(int eid, const GridPoints& points)
{
    return crackCard("CrackTip3D", 64, eid, 96511, points);
}

// The node numbers of a CrackTip3D that the full crack requires (node1 to node10 and node19 to node28).
GridPoints requiredOfFullCrack3d()
{
    return joined(run(1, 10), run(19, 28));
}

// Bare node records for the IDs `first` to `last`.
std::string gridCards(int first, int last)
{
    std::string text;
    for (int id = first; id <= last; ++id)
        text += "Node;" + std::to_string(id) + "\n";
    return text;
}

// Four global parameters of a ConnectorSearchParams.
const char* const GLOBAL_PARAMETERS =
    "ConnectorSearchParams;4;GeneratedDataPrint;1;GeometryCheckLevel;1;"
    "MaxDiameterHalvings;2;MoveEndPointsToProjection;1";

// The value of a parameter as a real (the parameter was written as a real).
double realValue(const ConnectorSearchParamsParameter& parameter)
{
    return std::get<double>(parameter.value.number);
}

std::int32_t integerValue(const ConnectorSearchParamsParameter& parameter)
{
    return std::get<std::int32_t>(parameter.value.number);
}

} // namespace

TEST_CASE("a CrackTip2D is the full crack with node1 to node10, or the symmetric half crack without node8 to node10",
          "[model][cards][crack]")
{
    // The full crack: node1 to node10 and, among the optional points, node12, node13 and node17 (field 19, on the third
    // line).
    const GridPoints fullPoints = joined(run(1, 10), {{12, 12}, {13, 13}, {17, 17}});
    // The half crack: node1 to node7, and the optional node11 to node14.
    const GridPoints halfPoints = joined(run(1, 7), run(11, 14));
    Model model = readBulk(crackTip2D(96101, fullPoints) + "\n" + crackTip2D(96102, halfPoints) + "\n" +
                           crackTip2D(96103, run(1, 18)));

    const CrackTip2DCard full = cardAt<CrackTip2DTable>(model, 0);
    REQUIRE((full.id == 96101 && full.propId == 96501));
    REQUIRE_FALSE(full.isHalfCrack());
    for (int number = 1; number <= 10; ++number)
        REQUIRE(full.nodes[static_cast<std::size_t>(number) - 1] == number);
    REQUIRE(full.nodes[10] == 0); // node11 is blank
    REQUIRE((full.nodes[11] == 12 && full.nodes[12] == 13));
    REQUIRE((full.nodes[16] == 17 && full.nodes[17] == 0));

    const CrackTip2DCard half = cardAt<CrackTip2DTable>(model, 1);
    REQUIRE(half.isHalfCrack());
    REQUIRE((half.nodes[6] == 7 && half.nodes[7] == 0 && half.nodes[8] == 0 && half.nodes[9] == 0));
    REQUIRE((half.nodes[10] == 11 && half.nodes[13] == 14 && half.nodes[14] == 0));

    // Every one of the 18 fields, the last on the third line.
    REQUIRE(cardAt<CrackTip2DTable>(model, 2).nodes[17] == 18);
    REQUIRE((model.findTable<CrackTip2DTable>()->rows().rowCount() == 3));
    requireRoundTrip(model);

    // The element is an element, in the space every element shares.
    REQUIRE_THROWS_AS(readBulk(crackTip2D(5, run(1, 10)) + "\nSpringOffsetExplicit;5;22;1;2"), base::DeckError);
}

TEST_CASE("a CrackTip2D names a CrackTip2DProp and its grid points, and follows their renumbering",
          "[model][cards][crack]")
{
    const GridPoints points = joined(run(1, 10), {{12, 12}});
    Model model =
        readBulk(gridCards(1, 12) + "IsoMat;1;2.1E+11;;0.3\nCrackTip2DProp;96501;1;0.1\n" + crackTip2D(96101, points));
    REQUIRE(unresolvedIn(model) == 0);

    RecordingVisitor visitor;
    model.table<CrackTip2DTable>().visitReferences(0, visitor);
    REQUIRE(visitor.fields.size() == 12); // the property and the eleven grid points that are not blank
    REQUIRE((visitor.fields[0] == "propId" && visitor.targets[0] == ReferenceTarget::Property));
    for (std::size_t index = 1; index < visitor.fields.size(); ++index)
        REQUIRE((visitor.fields[index] == "nodes" && visitor.targets[index] == ReferenceTarget::Node));

    // A point that does not exist is one unresolved reference, and so is a property.
    Model missing =
        readBulk(gridCards(1, 9) + "IsoMat;1;2.1E+11;;0.3\nCrackTip2DProp;96501;1;0.1\n" + crackTip2D(96101, points));
    REQUIRE(unresolvedIn(missing) == 2); // node10 and node12
    Model noProperty = readBulk(gridCards(1, 12) + crackTip2D(96101, points));
    REQUIRE(unresolvedIn(noProperty) == 1);

    Renumbering::apply(model, RenumberSpace::Node, Renumbering::offset(100));
    const CrackTip2DCard moved = cardAt<CrackTip2DTable>(model);
    REQUIRE((moved.nodes[0] == 101 && moved.nodes[9] == 110 && moved.nodes[11] == 112));
    REQUIRE(moved.nodes[10] == 0); // a blank field stays blank
    Renumbering::apply(model, RenumberSpace::Property, Renumbering::offset(1000));
    REQUIRE((cardAt<CrackTip2DTable>(model).propId == 97501 && cardAt<CrackTip2DPropTable>(model).id == 97501));
    Renumbering::apply(model, RenumberSpace::Element, Renumbering::offset(1000));
    REQUIRE(cardAt<CrackTip2DTable>(model).id == 97101);
    REQUIRE(unresolvedIn(model) == 0);
    requireRoundTrip(model);
}

TEST_CASE("a CrackTip2D refuses what the full and the half crack forms do not allow", "[model][cards][crack]")
{
    expectInvalid(crackTip2D(0, run(1, 10)), "id");
    expectInvalid(crackTip2D(100000000, run(1, 10)), "id"); // the format: id below 100,000,000
    expectInvalid(crackCard("CrackTip2D", 18, 1, 0, run(1, 10)), "propId");
    expectInvalid(crackTip2D(1, run(2, 10)), "node1");
    expectInvalid(crackTip2D(1, joined(run(1, 6), run(8, 10))), "node7");
    // node8 to node10 are all given or all blank.
    expectInvalid(crackTip2D(1, run(1, 9)), "node10");
    expectInvalid(crackTip2D(1, joined(run(1, 7), {{9, 9}, {10, 10}})), "node8");
    // The half crack (node8 to node10 blank) has no node15 to node18.
    expectInvalid(crackTip2D(1, joined(run(1, 7), {{15, 15}})), "node15");
    expectInvalid(crackTip2D(1, joined(run(1, 7), {{18, 18}})), "node18");
    expectInvalid(crackTip2D(1, joined(run(1, 10), {{11, -5}})), "node11");
}

TEST_CASE("a CrackTip3D is the full crack with node1 to node10 and node19 to node28, or the symmetric half crack",
          "[model][cards][crack]")
{
    // The full crack: the required points, the mid-plane node37 to node46 (all given) and the surface points up to
    // node64.
    const GridPoints fullPoints = joined(joined(requiredOfFullCrack3d(), run(37, 46)), run(47, 64));
    // The half crack: node1 to node7 and node19 to node25, with optional points node11 to node14, node29 to node32 and
    // node37 to node42.
    const GridPoints halfPoints =
        joined(joined(joined(run(1, 7), run(19, 25)), joined(run(11, 14), run(29, 32))), run(37, 42));
    Model model = readBulk(crackTip3D(96111, requiredOfFullCrack3d()) + "\n" + crackTip3D(96112, fullPoints) + "\n" +
                           crackTip3D(96113, halfPoints));

    const CrackTip3DCard minimal = cardAt<CrackTip3DTable>(model, 0);
    REQUIRE((minimal.id == 96111 && minimal.propId == 96511));
    REQUIRE_FALSE(minimal.isHalfCrack());
    REQUIRE((minimal.nodes[0] == 1 && minimal.nodes[9] == 10 && minimal.nodes[10] == 0 && minimal.nodes[18] == 19));
    REQUIRE((minimal.nodes[27] == 28 && minimal.nodes[28] == 0 && minimal.nodes[36] == 0)); // node37 is blank

    const CrackTip3DCard full = cardAt<CrackTip3DTable>(model, 1);
    REQUIRE((full.nodes[36] == 37 && full.nodes[45] == 46 && full.nodes[46] == 47));
    REQUIRE(full.nodes[63] == 64); // the last field of the card, on the ninth line

    const CrackTip3DCard half = cardAt<CrackTip3DTable>(model, 2);
    REQUIRE(half.isHalfCrack());
    REQUIRE((half.nodes[6] == 7 && half.nodes[7] == 0 && half.nodes[18] == 19 && half.nodes[24] == 25));
    REQUIRE((half.nodes[25] == 0 && half.nodes[36] == 37 && half.nodes[41] == 42 && half.nodes[42] == 0));
    requireRoundTrip(model);
}

TEST_CASE("a CrackTip3D names a CrackTip3DProp and its grid points, and follows their renumbering",
          "[model][cards][crack]")
{
    Model model = readBulk(gridCards(1, 28) + "IsoMat;1;2.1E+11;;0.3\nCrackTip3DProp;96511;1\n" +
                           crackTip3D(96111, requiredOfFullCrack3d()));
    REQUIRE(unresolvedIn(model) == 0);

    RecordingVisitor visitor;
    model.table<CrackTip3DTable>().visitReferences(0, visitor);
    REQUIRE(visitor.fields.size() == 21); // the property and the twenty required points
    REQUIRE((visitor.fields[0] == "propId" && visitor.targets[0] == ReferenceTarget::Property));
    REQUIRE((visitor.fields[20] == "nodes" && visitor.targets[20] == ReferenceTarget::Node));

    Renumbering::apply(model, RenumberSpace::Node, Renumbering::offset(1000));
    const CrackTip3DCard moved = cardAt<CrackTip3DTable>(model);
    REQUIRE((moved.nodes[0] == 1001 && moved.nodes[18] == 1019 && moved.nodes[27] == 1028 && moved.nodes[10] == 0));
    Renumbering::apply(model, RenumberSpace::Property, Renumbering::offset(1000));
    REQUIRE((cardAt<CrackTip3DTable>(model).propId == 97511 && cardAt<CrackTip3DPropTable>(model).id == 97511));
    REQUIRE(unresolvedIn(model) == 0);
    requireRoundTrip(model);
}

TEST_CASE("a CrackTip3D refuses what the full and the half crack forms do not allow", "[model][cards][crack]")
{
    expectInvalid(crackTip3D(0, requiredOfFullCrack3d()), "id");
    expectInvalid(crackCard("CrackTip3D", 64, 1, 0, requiredOfFullCrack3d()), "propId");
    // The full crack needs node1 to node10 and node19 to node28.
    expectInvalid(crackTip3D(1, joined(run(2, 10), run(19, 28))), "node1");
    expectInvalid(crackTip3D(1, joined(run(1, 10), run(20, 28))), "node19");
    expectInvalid(crackTip3D(1, joined(run(1, 10), joined(run(19, 25), run(27, 28)))), "node26");
    // node37 to node46 are all given or all blank: a partial mid-plane is a fatal error of the format.
    expectInvalid(crackTip3D(1, joined(requiredOfFullCrack3d(), run(37, 45))), "node46");
    expectInvalid(crackTip3D(1, joined(requiredOfFullCrack3d(), {{40, 40}})), "node37");
    // The half crack needs node1 to node7 and node19 to node25, and has none of the points the format excludes.
    const GridPoints halfRequired = joined(run(1, 7), run(19, 25));
    expectInvalid(crackTip3D(1, joined(run(1, 7), run(19, 24))), "node25");
    expectInvalid(crackTip3D(1, joined(halfRequired, {{15, 15}})), "node15");
    expectInvalid(crackTip3D(1, joined(halfRequired, {{27, 27}})), "node27");
    expectInvalid(crackTip3D(1, joined(halfRequired, {{44, 44}})), "node44");
    expectInvalid(crackTip3D(1, joined(halfRequired, {{55, 55}})), "node55");
    expectInvalid(crackTip3D(1, joined(halfRequired, {{64, 64}})), "node64");
    expectInvalid(crackTip3D(1, joined(requiredOfFullCrack3d(), {{11, -1}})), "node11");
    // node8 to node10 are all given or all blank in the full crack too.
    expectInvalid(crackTip3D(1, joined(run(1, 9), run(19, 28))), "node10");
}

TEST_CASE("a CrackTip2DProp has the defaults of the format and names a material", "[model][cards][crack]")
{
    Model model = readBulk(
        "CrackTip2DProp;96501;1;0.1\n"
        "CrackTip2DProp;96502;2;0.2;1;0.13;0.7;165.\n"
        "CrackTip2DProp;96503;1;0.3;;0.5\n"
        "IsoMat;1;2.1E+11;;0.3\n"
        "IsoMat;2;1.E+5;;0.3");
    const CrackTip2DPropCard minimal = cardAt<CrackTip2DPropTable>(model, 0);
    REQUIRE((minimal.id == 96501 && minimal.matId == 1 && minimal.thickness == 0.1));
    REQUIRE((minimal.planeCondition == 0 && minimal.nonStructMass == 0.0 && minimal.gammaCoefficient == 0.5 &&
             minimal.phiAngle == 180.0));
    const CrackTip2DPropCard full = cardAt<CrackTip2DPropTable>(model, 1);
    REQUIRE((full.matId == 2 && full.thickness == 0.2 && full.planeCondition == 1 && full.nonStructMass == 0.13));
    REQUIRE((full.gammaCoefficient == 0.7 && full.phiAngle == 165.0));
    // A blank planeCondition is 0, its format default.
    const CrackTip2DPropCard blankPlane = cardAt<CrackTip2DPropTable>(model, 2);
    REQUIRE((blankPlane.planeCondition == 0 && blankPlane.nonStructMass == 0.5));
    REQUIRE(unresolvedIn(model) == 0);

    RecordingVisitor visitor;
    model.table<CrackTip2DPropTable>().visitReferences(1, visitor);
    REQUIRE(visitor.fields == std::vector<std::string>{"matId"});
    REQUIRE(visitor.targets == std::vector<ReferenceTarget>{ReferenceTarget::Material});

    REQUIRE_THROWS_AS(readBulk("CrackTip2DProp;7;1;0.1\nPlaneProp;7;1;1."), base::DeckError); // one ID among them
    REQUIRE_THROWS_AS(readBulk("CrackTip2DProp;7;1;0.1\nCrackTip2DProp;7;1;0.2"), base::DeckError);
    Renumbering::apply(model, RenumberSpace::Material, Renumbering::offset(100));
    REQUIRE((cardAt<CrackTip2DPropTable>(model, 0).matId == 101 && cardAt<CrackTip2DPropTable>(model, 1).matId == 102));
    Renumbering::apply(model, RenumberSpace::Property, Renumbering::offset(1000));
    REQUIRE(cardAt<CrackTip2DPropTable>(model, 2).id == 97503);
    REQUIRE(unresolvedIn(model) == 0);
    requireRoundTrip(model);

    expectInvalid("CrackTip2DProp;0;1;0.1", "id");
    expectInvalid("CrackTip2DProp;7;0;0.1", "matId");
    expectInvalid("CrackTip2DProp;7;;0.1", "matId");
    expectInvalid("CrackTip2DProp;7;1", "thickness"); // required
    expectInvalid("CrackTip2DProp;7;1;0.", "thickness");
    expectInvalid("CrackTip2DProp;7;1;-0.1", "thickness");
    expectInvalid("CrackTip2DProp;7;1;0.1;2", "planeCondition");
    expectInvalid("CrackTip2DProp;7;1;0.1;-1", "planeCondition");
    expectInvalid("CrackTip2DProp;7;1;0.1;0;-0.5", "nonStructMass");
    expectInvalid("CrackTip2DProp;7;1;0.1;0;0.;xx", "gammaCoefficient");
}

TEST_CASE("a CrackTip3DProp has the defaults of the format and names a material", "[model][cards][crack]")
{
    Model model = readBulk(
        "CrackTip3DProp;96511;2\n"
        "CrackTip3DProp;96512;1;0.7;165.\n"
        "CrackTip3DProp;96513;1;;90.\n"
        "IsoMat;1;2.1E+11;;0.3\n"
        "IsoMat;2;1.E+5;;0.3");
    const CrackTip3DPropCard minimal = cardAt<CrackTip3DPropTable>(model, 0);
    REQUIRE(
        (minimal.id == 96511 && minimal.matId == 2 && minimal.gammaCoefficient == 0.5 && minimal.phiAngle == 180.0));
    const CrackTip3DPropCard full = cardAt<CrackTip3DPropTable>(model, 1);
    REQUIRE((full.matId == 1 && full.gammaCoefficient == 0.7 && full.phiAngle == 165.0));
    const CrackTip3DPropCard blankGamma = cardAt<CrackTip3DPropTable>(model, 2);
    REQUIRE((blankGamma.gammaCoefficient == 0.5 && blankGamma.phiAngle == 90.0));

    RecordingVisitor visitor;
    model.table<CrackTip3DPropTable>().visitReferences(0, visitor);
    REQUIRE(visitor.fields == std::vector<std::string>{"matId"});
    REQUIRE(visitor.targets == std::vector<ReferenceTarget>{ReferenceTarget::Material});

    Renumbering::apply(model, RenumberSpace::Material, Renumbering::offset(100));
    REQUIRE((cardAt<CrackTip3DPropTable>(model, 0).matId == 102 && cardAt<CrackTip3DPropTable>(model, 1).matId == 101));
    requireRoundTrip(model);

    expectInvalid("CrackTip3DProp;0;1", "id");
    expectInvalid("CrackTip3DProp;7", "matId");
    expectInvalid("CrackTip3DProp;7;0", "matId");
    expectInvalid("CrackTip3DProp;7;1;xx", "gammaCoefficient");
}

TEST_CASE("the patch numbers of a Seam name properties or elements as its patchKind says", "[model][cards][seam]")
{
    Model model = readBulk("IsoMat;1;2.1E+11;;0.3\nShellProp;37;1;0.1\nShellProp;52;1;0.1\nSeamProp;96521;1;;2.\n" +
                           gridCards(1, 4) +
                           "Node;21450\n"
                           "Node;63318\n"
                           "ShellQuad4;201;37;1;2;3;4\n"
                           "ShellQuad4;202;52;1;2;3;4\n"
                           "Seam;96121;96521;;;37;52;;;21450;;63318\n"
                           "Seam;96122;96521;;Elements;201;202;;;21450;;63318\n"
                           "Seam;96124;96521;;;37;52;;;;0.;;0.;0.;10.;0.;0.");
    REQUIRE(unresolvedIn(model) == 0);

    RecordingVisitor patches;
    model.table<SeamTable>().visitReferences(0, patches);
    REQUIRE(patches.fields == std::vector<std::string>{"propId", "patchAStart", "patchBStart", "nodes", "nodes"});
    REQUIRE(patches.targets == std::vector<ReferenceTarget>{ReferenceTarget::Property, ReferenceTarget::Property,
                                                            ReferenceTarget::Property, ReferenceTarget::Node,
                                                            ReferenceTarget::Node});
    RecordingVisitor elements;
    model.table<SeamTable>().visitReferences(1, elements);
    REQUIRE(elements.targets == std::vector<ReferenceTarget>{ReferenceTarget::Property, ReferenceTarget::Element,
                                                             ReferenceTarget::Element, ReferenceTarget::Node,
                                                             ReferenceTarget::Node});
    RecordingVisitor located;
    model.table<SeamTable>().visitReferences(2, located);
    REQUIRE(located.fields ==
            std::vector<std::string>{"propId", "patchAStart", "patchBStart"}); // no grid point: the coordinates

    // The reference is of the kind the patchKind says: properties 201 and 202 do not satisfy the elements of an
    // Elements seam, and elements 37 and 52 do not satisfy the ShellProp properties of the first format.
    const std::string common =
        "IsoMat;1;2.1E+11;;0.3\nShellProp;1;1;0.1\nSeamProp;96521;1;;2.\nNode;21450\nNode;63318\n";
    Model propertiesNamedByElements = readBulk(
        common + "ShellProp;201;1;0.1\nShellProp;202;1;0.1\nSeam;96122;96521;;Elements;201;202;;;21450;;63318");
    REQUIRE(unresolvedIn(propertiesNamedByElements) == 2);
    Model elementsNamedByProperties =
        readBulk(common + gridCards(1, 4) +
                 "ShellQuad4;37;1;1;2;3;4\nShellQuad4;52;1;1;2;3;4\nSeam;96121;96521;;;37;52;;;21450;;63318");
    REQUIRE(unresolvedIn(elementsNamedByProperties) == 2);
}

TEST_CASE("a renumbering of the properties or the elements follows the patches of a Seam by its patchKind",
          "[model][cards][seam]")
{
    Model model = readBulk("IsoMat;1;2.1E+11;;0.3\nShellProp;37;1;0.1\nShellProp;52;1;0.1\nSeamProp;96521;1;;2.\n" +
                           gridCards(1, 4) +
                           "Node;21450\n"
                           "Node;63318\n"
                           "ShellQuad4;201;37;1;2;3;4\n"
                           "ShellQuad4;202;52;1;2;3;4\n"
                           "Seam;96121;96521;;;37;52;;;21450;;63318\n"
                           "Seam;96122;96521;;Elements;201;202;;;21450;;63318");
    Renumbering::apply(model, RenumberSpace::Property, Renumbering::offset(1000));
    const SeamCard byProperty = cardAt<SeamTable>(model, 0);
    REQUIRE((byProperty.propId == 97521 && byProperty.patchAStart == 1037 && byProperty.patchBStart == 1052));
    const SeamCard byElement = cardAt<SeamTable>(model, 1);
    REQUIRE((byElement.propId == 97521 && byElement.patchAStart == 201 &&
             byElement.patchBStart == 202)); // elements are not properties
    Renumbering::apply(model, RenumberSpace::Element, Renumbering::offset(1000));
    REQUIRE(cardAt<SeamTable>(model, 0).id == 97121);
    REQUIRE(cardAt<SeamTable>(model, 0).patchAStart == 1037); // a property is not an element
    REQUIRE(
        (cardAt<SeamTable>(model, 1).patchAStart == 1201 && cardAt<SeamTable>(model, 1).patchBStart == 1202));
    Renumbering::apply(model, RenumberSpace::Node, Renumbering::offset(1000));
    REQUIRE(cardAt<SeamTable>(model, 0).nodes == std::array<base::EntityId, 2>{22450, 64318});
    REQUIRE(unresolvedIn(model) == 0);
    requireRoundTrip(model);

    REQUIRE_THROWS_AS(readBulk("Seam;5;96521;;;37;52;;;1;;2\nCrackTip2D;5;1;1;2;3;4;5;6;7;8;9;10"),
                      base::DeckError);
}

TEST_CASE("a Seam refuses what its two formats and its patchKind do not allow", "[model][cards][seam]")
{
    expectInvalid("Seam;0;96521;;;37;52;;;1;;2", "id");
    expectInvalid("Seam;1;0;;;37;52;;;1;;2", "propId");
    expectInvalid("Seam;1;2;;;;52;;;1;;2", "patchAStart");
    expectInvalid("Seam;1;2;;;37;52;-4;;1;;2", "patchAEnd");
    expectInvalid("Seam;1;2;;SOLID;37;52;;;1;;2", "patchKind");
    requireRoundTrip(readBulk("Seam;1;2;ABCDEFGHI;;37;52;;;1;;2"));
    // patchKind Elements: two different elements.
    expectInvalid("Seam;1;2;;Elements;201;;;;1;;2", "patchBStart");
    expectInvalid("Seam;1;2;;Elements;201;201;;;1;;2", "patchBStart");
    expectInvalid("Seam;1;2;;Elements;201;202;203;203;1;;2", "patchBEnd");
    // The grid points are both required in the first format.
    expectInvalid("Seam;1;2;;;37;52;;;1", "endNode");
    expectInvalid("Seam;1;2;;;37;52;;;;;2", "startNode");
    expectInvalid("Seam;1;2;;;37;52", "startNode"); // no second line
    // The alternate format has six reals at most, and a card with none is not that format.
    expectInvalid("Seam;1;2;;;37;52;;;;1.;;2.;3.;4.;xx;6.", "endY");
}

TEST_CASE("a ConnectorSearchParams has its global parameters, then the sections of an element type",
          "[model][cards][connectorSearchParams]")
{
    Model model = readModelText(
        std::string(GLOBAL_PARAMETERS) + "\nConnectorSearchParams;;Fastener;4;;;GeometryCheckLevel;3\n", false);
    const ConnectorSearchParamsCard across = cardAt<ConnectorSearchParamsTable>(model, 0);
    REQUIRE(across.global.size() == 4);
    REQUIRE((across.global[0].name == "GeneratedDataPrint" && across.global[3].name == "MoveEndPointsToProjection" &&
             integerValue(across.global[3]) == 1));
    const ConnectorSearchParamsCard blanks = cardAt<ConnectorSearchParamsTable>(model, 1);
    REQUIRE((blanks.global.empty() && blanks.sections.size() == 1));
    REQUIRE((blanks.sections[0].element == ConnectorSearchParamsElement::Fastener &&
             blanks.sections[0].parameters.size() == 1));

    // The card may be written in lower case, separated by tabs.
    const Model tabs = readBulk("ConnectorSearchParams;1;GeneratedDataPrint;1");
    const ConnectorSearchParamsCard fromTabs = cardAt<ConnectorSearchParamsTable>(tabs);
    REQUIRE(fromTabs.global.size() == 1);
    REQUIRE((fromTabs.global[0].name == "GeneratedDataPrint" && integerValue(fromTabs.global[0]) == 1));

    // Keywords are matched without regard to the case, and a card with no parameter is allowed.
    const Model lower = readBulk("ConnectorSearchParams;;Weld;4;MaxEndPointMoves;2");
    REQUIRE((cardAt<ConnectorSearchParamsTable>(lower).sections.size() == 1 &&
             cardAt<ConnectorSearchParamsTable>(lower).sections[0].element == ConnectorSearchParamsElement::Weld));
    const Model empty = readBulk("ConnectorSearchParams");
    REQUIRE((cardAt<ConnectorSearchParamsTable>(empty).global.empty() &&
             cardAt<ConnectorSearchParamsTable>(empty).sections.empty()));
    requireRoundTrip(empty);
    requireRoundTrip(readBulk(GLOBAL_PARAMETERS));
}

TEST_CASE("a ConnectorSearchParams keeps a name the table does not list, and checks the values of the names it lists",
          "[model][cards][connectorSearchParams]")
{
    const Model model = readBulk(
        "ConnectorSearchParams;6;SKIN;1;FUTURE;2.5;MaxShellNormalAngle;-1.;MaxShellNormalAngle;-1;ProjectionTolerance;-"
        "0.5;ProjectionToleranceSwitches;12");
    const ConnectorSearchParamsCard card = cardAt<ConnectorSearchParamsTable>(model);
    REQUIRE(card.global.size() == 6);
    REQUIRE((card.global[0].name == "SKIN" && integerValue(card.global[0]) == 1));
    REQUIRE((card.global[1].name == "FUTURE" && realValue(card.global[1]) == 2.5));
    REQUIRE((realValue(card.global[2]) == -1.0 && integerValue(card.global[3]) == -1)); // -1 skips the check
    REQUIRE(realValue(card.global[4]) == -0.5); // PROJTOL is a magnitude: a negative value is the format's option
    REQUIRE(integerValue(card.global[5]) == 12);
    REQUIRE_NOTHROW(
        readBulk("ConnectorSearchParams;6;ProjectionToleranceSwitches;2112;MaxEndPointMoves;-3;MaxProjectionDistance;0."
                 ";PatchStiffnessFactor;0.1;PatchDiameterFactor;10;DiagnosticTableUnit;7"));
    requireRoundTrip(model);

    expectInvalid("ConnectorSearchParams;1;GeneratedDataPrint;3", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;StopAfterConnectivityCheck;3", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;GeometryCheckLevel;4", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;MaxDiameterHalvings;9", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;WeldMass;2", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;MoveEndPointsToProjection;-1", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;MaxShellNormalAngle;95.", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;MaxShellNormalAngle;-2.", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;SeamEndMinEdgeAngle;45.", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;SeamEndMaxNormalAngle;100.", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;PatchDiameterFactor;0.5", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;MaxProjectionDistance;-0.1", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;PatchStiffnessFactor;-1.", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;ProjectionTolerance;1.5", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;DiagnosticTableUnit;-1", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;ProjectionToleranceSwitches;3111",
                  "parameterValue"); // each digit is 0, 1 or 2
    expectInvalid("ConnectorSearchParams;1;ProjectionToleranceSwitches;22222", "parameterValue");
    expectInvalid("ConnectorSearchParams;1;MaxEndPointMoves;2.5", "parameterValue"); // an integer parameter
    expectInvalid("ConnectorSearchParams;;Weld;4;StopAfterConnectivityCheck;1",
                  "parameterName");                                                  // CHKRUN is global
    expectInvalid("ConnectorSearchParams;1;MaxShellNormalAngle", "parameterValue1"); // a name needs its value
    expectInvalid("ConnectorSearchParams;2;MaxShellNormalAngle;15.;GeneratedDataPrint", "parameterValue2");
    expectInvalid("ConnectorSearchParams;1;MaxShellNormalAngle;Other", "parameterValue1"); // a keyword is not a value
    expectInvalid("ConnectorSearchParams;1;MaxShellNormalAngle;xx", "parameterValue1");
    expectInvalid("ConnectorSearchParams;1;5;2", "parameterName"); // a name starts with a letter
    oor::testing::requireModelFileRoundTrip(readBulk("ConnectorSearchParams;1;ABCDEFGHI;1"));
}

TEST_CASE(
    "the catalogue of the ConnectorSearchParams parameters has the table of the format, each default inside "
    "its own range",
    "[model][cards][connectorSearchParams]")
{
    const std::span<const ConnectorSearchParamsInfo> catalogue = connectorSearchParamsCatalogue();
    REQUIRE(catalogue.size() == 16);
    for (const ConnectorSearchParamsInfo& info : catalogue)
    {
        INFO(info.name);
        ConnectorSearchParamsValue value;
        if (info.kind == ConnectorSearchParamsKind::Integer)
            value.number = static_cast<std::int32_t>(info.defaultValue);
        else
            value.number = info.defaultValue;
        REQUIRE(connectorSearchParamsValueProblem(info, value).empty());
        REQUIRE(findConnectorSearchParam(info.name) == &info);
    }
    const ConnectorSearchParamsInfo* printSwitch = findConnectorSearchParam("GeneratedDataPrint");
    REQUIRE(printSwitch != nullptr);
    REQUIRE((printSwitch->kind == ConnectorSearchParamsKind::Integer && printSwitch->defaultValue == 0.0));
    REQUIRE(connectorSearchParamsRuleText(*printSwitch) == "one of 0, 1, 2, 11, 12, 100, 101, 111, 200, 201 or 211");
    REQUIRE(connectorSearchParamsRuleText(*findConnectorSearchParam("MaxShellNormalAngle")) ==
            "a real from 0 to 90, or -1");
    REQUIRE(findConnectorSearchParam("ProjectionTolerance")->defaultValue == 0.02);
    REQUIRE(findConnectorSearchParam("ProjectionToleranceSwitches")->defaultValue == 1111.0);
    REQUIRE(findConnectorSearchParam("StopAfterConnectivityCheck")->onlyGlobal);
    REQUIRE_FALSE(findConnectorSearchParam("GeometryCheckLevel")->onlyGlobal);
    REQUIRE(findConnectorSearchParam("SKIN") == nullptr);
}
