// The tables of the named queries a companion solver reads, on small models: the face a FacePressureLoad names on
// each solid shape (pressureTable, loadResultant), the type of the columns of materialsTable whatever materials the
// model holds, and the surfaces of the contact bodies (contactFacesTable).

#include "oor/query/named/NamedQueryRegistry.hpp"
#include "oor/query/operators/ExecutionContext.hpp"
#include "oor/query/table/QueryTable.hpp"
#include "support/ModelTestSupport.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

using namespace oor;
namespace q = oor::query;
using oor::testing::readModelText;

namespace
{

std::shared_ptr<const q::QueryTable> runNamed(const std::string& name, const std::string& modelText)
{
    const auto model = std::make_shared<model::Model>(readModelText(modelText));
    q::ExecutionContext context;
    const q::QueryArguments arguments;
    const q::QueryRun run{model, arguments, context, nullptr, {}};
    return q::NamedQueryRegistry::instance().run(name, run);
}

// The grid points of the face of row `row` of a table, in its column `column` (that of pressureTable by default).
std::vector<std::int32_t> faceOf(const q::QueryTable& table, std::size_t row, const char* column = "faceNodes")
{
    const q::QueryColumn& faces = table.column(column);
    const auto nodes = faces.child()->as<std::int32_t>();
    const auto begin = static_cast<std::size_t>(faces.listBegin(row));
    const auto length = static_cast<std::size_t>(faces.listLength(row));
    return std::vector<std::int32_t>(nodes.begin() + static_cast<std::ptrdiff_t>(begin),
                                     nodes.begin() + static_cast<std::ptrdiff_t>(begin + length));
}

using Face = std::vector<std::int32_t>;

// A pyramid on the unit square, its apex 5 above the centre, and the start of a FacePressureLoad on it.
const std::string PYRAMID = "Node;1;;0.;0.;0.\n"
                            "Node;2;;1.;0.;0.\n"
                            "Node;3;;1.;1.;0.\n"
                            "Node;4;;0.;1.;0.\n"
                            "Node;5;;0.5;0.5;1.\n"
                            "SolidPyramid;1;1;1;2;3;4;5\n"
                            "SolidProp;1;1\n"
                            "IsoMat;1;200000000000.;;0.3;7800.\n";
const std::string ON_PYRAMID = "FacePressureLoad;2;1;1000000.;;;;";

} // namespace

TEST_CASE("a FacePressureLoad names each of the five faces of a pyramid", "[queries][named][pressure]")
{
    // The base by two opposite corners, each triangle by the two corners of its edge on the base, in either order.
    const auto table = runNamed("pressureTable", PYRAMID + ON_PYRAMID + "1;3\n" + ON_PYRAMID + "4;2\n" + ON_PYRAMID +
                                                     "1;2\n" + ON_PYRAMID + "3;2\n" + ON_PYRAMID + "3;4\n" +
                                                     ON_PYRAMID + "1;4\n");
    REQUIRE(table->rowCount() == 6);
    // The corners turn for the outward normal: the base seen from below, a triangle from its base edge to the apex.
    CHECK(faceOf(*table, 0) == Face{1, 4, 3, 2});
    CHECK(faceOf(*table, 1) == Face{1, 4, 3, 2});
    CHECK(faceOf(*table, 2) == Face{1, 2, 5});
    CHECK(faceOf(*table, 3) == Face{2, 3, 5});
    CHECK(faceOf(*table, 4) == Face{3, 4, 5});
    CHECK(faceOf(*table, 5) == Face{4, 1, 5});
}

TEST_CASE("a corner and the apex of a pyramid name no face", "[queries][named][pressure]")
{
    // Their edge belongs to two triangles: the two grid points are given back as they are, not a face of the element.
    const auto table = runNamed("pressureTable", PYRAMID + ON_PYRAMID + "1;5\n" + ON_PYRAMID + "5;3\n" + ON_PYRAMID +
                                                     "2;2\n" + ON_PYRAMID + "1;9\n");
    REQUIRE(table->rowCount() == 4);
    CHECK(faceOf(*table, 0) == Face{1, 5});
    CHECK(faceOf(*table, 1) == Face{5, 3});
    CHECK(faceOf(*table, 2) == Face{2, 2});
    CHECK(faceOf(*table, 3) == Face{1, 9});
}

TEST_CASE("the same pressure on the five faces of a pyramid has no resultant", "[queries][named][pressure]")
{
    const auto table = runNamed("loadResultant", PYRAMID + ON_PYRAMID + "1;3\n" + ON_PYRAMID + "1;2\n" + ON_PYRAMID +
                                                     "2;3\n" + ON_PYRAMID + "3;4\n" + ON_PYRAMID + "4;1\n");
    REQUIRE(table->rowCount() == 1);
    const double pressure = 1.0e6;
    for (const char* name : {"fx", "fy", "fz", "mx", "my", "mz"})
    {
        INFO(name);
        CHECK(std::fabs(table->column(name).as<double>()[0]) < 1.0e-9 * pressure);
    }
}

TEST_CASE("a FacePressureLoad names the faces of the other solids as before", "[queries][named][pressure]")
{
    const std::string model = "Node;1;;0.;0.;0.\n"
                              "Node;2;;1.;0.;0.\n"
                              "Node;3;;1.;1.;0.\n"
                              "Node;4;;0.;1.;0.\n"
                              "Node;5;;0.;0.;1.\n"
                              "Node;6;;1.;0.;1.\n"
                              "Node;7;;1.;1.;1.\n"
                              "Node;8;;0.;1.;1.\n"
                              "SolidHexa;1;1;1;2;3;4;5;6;7;8\n"
                              "SolidPenta;2;1;1;2;3;5;6;7\n"
                              "SolidTetra;3;1;1;2;3;5\n"
                              "SolidProp;1;1\n"
                              "IsoMat;1;200000000000.;;0.3;7800.\n"
                              // a hexahedron: two opposite corners of the face
                              "FacePressureLoad;2;1;1.;;;;1;3\n"
                              "FacePressureLoad;2;1;1.;;;;2;7\n"
                              // a pentahedron: a triangle by one corner, a quadrilateral by two opposite corners
                              "FacePressureLoad;2;2;1.;;;;1;\n"
                              "FacePressureLoad;2;2;1.;;;;6;\n"
                              "FacePressureLoad;2;2;1.;;;;1;6\n"
                              // a tetrahedron: a corner of the face and the corner that is not on it
                              "FacePressureLoad;2;3;1.;;;;1;5\n"
                              "FacePressureLoad;2;3;1.;;;;2;1\n";
    const auto table = runNamed("pressureTable", model);
    REQUIRE(table->rowCount() == 7);
    CHECK(faceOf(*table, 0) == Face{1, 4, 3, 2});
    CHECK(faceOf(*table, 1) == Face{2, 3, 7, 6});
    CHECK(faceOf(*table, 2) == Face{1, 3, 2});
    CHECK(faceOf(*table, 3) == Face{5, 6, 7});
    CHECK(faceOf(*table, 4) == Face{1, 2, 6, 5});
    CHECK(faceOf(*table, 5) == Face{1, 3, 2});
    CHECK(faceOf(*table, 6) == Face{2, 3, 5});
}

namespace
{

const std::string ANISOTROPIC_3D =
    "AnisoMat3D;1;270000000000.;115000000000.;115000000000.;0.;0.;0.;270000000000.;115000000000.;0.;0.;0.;"
    "270000000000.;0.;0.;0.;77000000000.;0.;0.;77000000000.;0.;77000000000.;7800.;1.e-5;1.e-5;1.e-5;0.;0.;0.\n";
const std::string ANISOTROPIC_2D = "AnisoMat2D;2;80000000000.;25000000000.;0.;80000000000.;0.;30000000000.;2700.;"
                                   "2.e-5;2.e-5;0.\n";
const std::string ISOTROPIC = "IsoMat;3;200000000000.;;0.3;7800.;1.2e-5;20.\n";

// The value of a column of numbers at a row, NaN for a null.
double numberAt(const q::QueryTable& table, const char* name, std::size_t row)
{
    const q::QueryColumn& column = table.column(name);
    REQUIRE(column.type() == q::ColumnType::Float64);
    return column.isNull(row) ? std::nan("") : column.as<double>()[row];
}

} // namespace

TEST_CASE("pressureTable gives the traction on the side of an axisymmetric element", "[queries][named]")
{
    const auto table = runNamed("pressureTable",
                                "[model]\nNode;1;;1.;0.;0.\nNode;2;;2.;0.;0.\nNode;3;;2.;0.;1.\nNode;4;;1.;0.;1.\n"
                                "AxisymQuad4;7;1;1;2;3;4\nAxisymTractionLoad;5;7;10.;20.;2;3;30.\n");
    REQUIRE(table->rowCount() == 1);
    CHECK(faceOf(*table, 0) == std::vector<std::int32_t>{2, 3});
    CHECK(table->column("elementId").as<std::int32_t>()[0] == 7);
    CHECK(table->column("p1").as<double>()[0] == 10.0);
    CHECK(table->column("p2").as<double>()[0] == 20.0);
    CHECK(table->column("tractionAngle").as<double>()[0] == 30.0);
}

TEST_CASE("subcasesTable gives the static subcases of a constant and of a variable preload", "[queries][named]")
{
    // StaticSubcaseSelection alone is that of the variant Buckling; the variant Preload is a selection of its own.
    const auto table = runNamed("subcasesTable",
                                "[executive]\nSolutionSequence;105\n[case]\nSubcaseStart;1\nSubcaseStart;2\n"
                                "SubcaseStart;3\nStaticSubcaseSelection;1;Buckling\nStaticSubcaseSelection;2;Preload\n"
                                "SubcaseStart;4\nStaticSubcaseSelection;2\nSubcaseStart;5\n"
                                "StaticSubcaseSelection;1;Preload\n[model]\nNode;1;;0.;0.;0.\n");
    REQUIRE(table->rowCount() == 5);
    const q::QueryColumn& variable = table->column("staticSubcaseSelection");
    const q::QueryColumn& constant = table->column("preloadSubcaseSelection");
    REQUIRE(constant.type() == q::ColumnType::Int32);
    CHECK(variable.isNull(0));
    CHECK(constant.isNull(0));
    CHECK(variable.as<std::int32_t>()[2] == 1);
    CHECK(constant.as<std::int32_t>()[2] == 2);
    CHECK(variable.as<std::int32_t>()[3] == 2);
    CHECK(constant.isNull(3));
    CHECK(variable.isNull(4));
    CHECK(constant.as<std::int32_t>()[4] == 1);
}

TEST_CASE("subcasesTable gives the method of complex eigenvalues a subcase selects", "[queries][named]")
{
    // ComplexEigenMethodSelection is inherited from the global section like any selection; none gives a null.
    const auto table = runNamed("subcasesTable",
                                "[executive]\nSolutionSequence;144\n[case]\nComplexEigenMethodSelection;101\n"
                                "SubcaseStart;1\nSubcaseStart;2\nComplexEigenMethodSelection;102\n"
                                "[model]\nNode;1;;0.;0.;0.\n");
    REQUIRE(table->rowCount() == 2);
    const q::QueryColumn& method = table->column("complexMethod");
    REQUIRE(method.type() == q::ColumnType::Int32);
    CHECK(method.as<std::int32_t>()[0] == 101);
    CHECK(method.as<std::int32_t>()[1] == 102);
    const auto plain = runNamed("subcasesTable",
                                "[executive]\nSolutionSequence;144\n[case]\nSubcaseStart;1\n"
                                "[model]\nNode;1;;0.;0.;0.\n");
    CHECK(plain->column("complexMethod").isNull(0));
}

TEST_CASE("subcasesTable gives the number of modes a subcase of normal modes takes", "[queries][named]")
{
    // ModeRepetition is inherited from the global section like a selection; a subcase without one has none.
    const auto table = runNamed("subcasesTable",
                                "[executive]\nSolutionSequence;103\n[case]\nModeRepetition;2\n"
                                "SubcaseStart;1\nSubcaseStart;3\nModeRepetition;4\n"
                                "[model]\nNode;1;;0.;0.;0.\n");
    REQUIRE(table->rowCount() == 2);
    const q::QueryColumn& repetition = table->column("modeRepetition");
    REQUIRE(repetition.type() == q::ColumnType::Int32);
    CHECK(repetition.as<std::int32_t>()[0] == 2);
    CHECK(repetition.as<std::int32_t>()[1] == 4);
    const auto plain = runNamed("subcasesTable",
                                "[executive]\nSolutionSequence;103\n[case]\nSubcaseStart;1\n"
                                "[model]\nNode;1;;0.;0.;0.\n");
    CHECK(plain->column("modeRepetition").isNull(0));
}

TEST_CASE("controlSurfacesTable gives the tables of the deflection limits of a control surface", "[queries][named]")
{
    // lowerLimitTableId and upperLimitTableId name the TableDynamic of the limits against the dynamic pressure: their
    // limit values are null then; a surface with constant limits has no table.
    const auto table = runNamed("controlSurfacesTable",
                                "[executive]\nSolutionSequence;144\n[case]\nSubcaseStart;1\n"
                                "[model]\nRectFrameByPoints;7;;0.75;0.;0.;0.75;0.;1.;1.75;0.;0.\n"
                                "AeroBoxList;26;103;107\nAeroBoxList;27;100;101\n"
                                "TableDynamic;61;;;0.;-0.3;0.01;-0.01;EndTable\n"
                                "TableDynamic;62;;;0.;0.3;0.01;0.01;EndTable\n"
                                "AeroControlSurface;1;FLAP;7;26;;;;;;;;;;;61;62\n"
                                "AeroControlSurface;2;TAB;7;27;;;;;;;-0.25;0.25\n");
    REQUIRE(table->rowCount() == 2);
    const q::QueryColumn& lower = table->column("positionLowerTableId");
    const q::QueryColumn& upper = table->column("positionUpperTableId");
    REQUIRE(lower.type() == q::ColumnType::Int32);
    CHECK(lower.as<std::int32_t>()[0] == 61);
    CHECK(upper.as<std::int32_t>()[0] == 62);
    CHECK(std::isnan(numberAt(*table, "positionLower", 0)));
    CHECK(lower.isNull(1));
    CHECK(upper.isNull(1));
    CHECK(table->column("positionUpper").as<double>()[1] == 0.25);
}

TEST_CASE("controlSurfacesTable gives the lists of the structural grid points of each component", "[queries][named]")
{
    // An AeroControlSurfaceNodes gives the IdList of each component: its IDs beside the grid points they hold; a
    // surface without the card has none.
    const auto table = runNamed("controlSurfacesTable",
                                "[executive]\nSolutionSequence;144\n[case]\nSubcaseStart;1\n"
                                "[model]\nRectFrameByPoints;7;;0.75;0.;0.;0.75;0.;1.;1.75;0.;0.\n"
                                "AeroBoxList;26;103;107\nAeroBoxList;27;100;101\nAeroBoxList;28;104;108\n"
                                "IdList;41;3;6\nIdList;42;9\n"
                                "AeroControlSurface;1;FLAP;7;26;7;28\n"
                                "AeroControlSurface;2;TAB;7;27\n"
                                "AeroControlSurfaceNodes;5;FLAP;41;42\n");
    REQUIRE(table->rowCount() == 2);
    const q::QueryColumn& first = table->column("structureSetId1");
    const q::QueryColumn& second = table->column("structureSetId2");
    REQUIRE(first.type() == q::ColumnType::Int32);
    CHECK(first.as<std::int32_t>()[0] == 41);
    CHECK(second.as<std::int32_t>()[0] == 42);
    CHECK(first.isNull(1));
    CHECK(second.isNull(1));
}

TEST_CASE("the constants of materialsTable are numbers whatever materials the model holds", "[queries][named]")
{
    // An AnisoMat3D keeps six expansion coefficients and an AnisoMat2D three under the name an IsoMat gives to its
    // one coefficient: the column `a` stays a column of numbers, with none for the anisotropic materials.
    for (const std::string& materials :
         {ANISOTROPIC_3D, ANISOTROPIC_2D, ANISOTROPIC_3D + ANISOTROPIC_2D, ANISOTROPIC_3D + ANISOTROPIC_2D + ISOTROPIC})
    {
        INFO(materials);
        const auto table = runNamed("materialsTable", materials);
        const auto rows = static_cast<std::size_t>(table->rowCount());
        REQUIRE(rows >= 1);
        for (const char* name : {"e", "g", "nu", "density", "a", "referenceTemperature", "structuralDamping", "e1",
                                 "e2", "nu12", "g12"})
        {
            INFO(name);
            CHECK(table->column(name).type() == q::ColumnType::Float64);
        }
        const auto ids = table->column("matId").as<std::int32_t>();
        for (std::size_t row = 0; row < rows; ++row)
        {
            if (ids[row] == 3)
            {
                CHECK(numberAt(*table, "a", row) == Catch::Approx(1.2e-5));
                CHECK(numberAt(*table, "e", row) == Catch::Approx(2.0e11));
            }
            else
            {
                CHECK(std::isnan(numberAt(*table, "a", row)));
                CHECK(numberAt(*table, "density", row) == Catch::Approx(ids[row] == 1 ? 7800.0 : 2700.0));
            }
        }
    }
}

TEST_CASE("contactFacesTable gives every face of the bodies in contact", "[queries][named][contact]")
{
    // Body 1: two cubes one on the other (elements 1 and 2). Body 2: a ShellQuad8 without its last mid-side point and a
    // ShellTria3 1.2 above them, 0.2 thick and offset by 0.1. Body 3 is in no pair.
    std::string model = "IsoMat;1;2.E+5;;0.3\nSolidProp;1;1\nShellProp;2;1;0.2;1\n";
    const char* const corners[4] = {"0.;0.", "1.;0.", "1.;1.", "0.;1."};
    for (int layer = 0; layer < 3; ++layer)
        for (int corner = 0; corner < 4; ++corner)
            model += "Node;" + std::to_string(1 + 4 * layer + corner) + ";;" + corners[corner] + ";" +
                     std::to_string(layer) + ".\n";
    model +=
        "Node;21;;0.;0.;3.2\nNode;22;;1.;0.;3.2\nNode;23;;1.;1.;3.2\nNode;24;;0.;1.;3.2\n"
        "Node;25;;0.5;0.;3.2\nNode;26;;1.;0.5;3.2\nNode;27;;0.5;1.;3.2\nNode;28;;2.;0.;3.2\n"
        "SolidHexa;1;1;1;2;3;4;5;6;7;8\nSolidHexa;2;1;5;6;7;8;9;10;11;12\n"
        "ShellQuad8;3;2;21;22;23;24;25;26;27;;;;;;;;0.1\nShellTria3;4;2;22;28;23;;;0.1\nShellTria3;5;2;22;28;23\n"
        "ContactElemSurface;1;1;2\nContactElemSurface;2;3;4\nContactElemSurface;3;5\n"
        "ContactBody;1;ThreeDimensional;Deformable;1\nContactBody;2;ThreeDimensional;Deformable;2\n"
        "ContactBody;3;ThreeDimensional;Deformable;3\n"
        "ContactTable;5;;;1;;;Secondary;2;0.1;;;;1;Primary;1\n";
    const auto table = runNamed("contactFacesTable", model);
    // The two cubes have ten faces outside, the one between them is no surface; then the two shells.
    REQUIRE(table->rowCount() == 12);
    const auto bodies = table->column("body").as<std::int32_t>();
    const auto elements = table->column("elementId").as<std::int32_t>();
    for (std::size_t row = 0; row < 10; ++row)
    {
        INFO(row);
        CHECK(bodies[row] == 1);
        CHECK(elements[row] == (row < 5 ? 1 : 2));
        CHECK(table->column("isShell").boolAt(row) == false);
        CHECK(numberAt(*table, "halfThickness", row) == 0.0);
        Face face = faceOf(*table, row, "face");
        std::sort(face.begin(), face.end());
        CHECK(face != Face{5, 6, 7, 8});
    }
    const std::size_t triangle = elements[10] == 4 ? 10 : 11;
    const std::size_t quadrilateral = 21 - triangle;
    CHECK(elements[triangle] == 4);
    CHECK(faceOf(*table, triangle, "face") == Face{22, 28, 23});
    CHECK(elements[quadrilateral] == 3);
    CHECK(faceOf(*table, quadrilateral, "face") == Face{21, 22, 23, 24, 25, 26, 27, 0});
    for (const std::size_t row : {triangle, quadrilateral})
    {
        CHECK(bodies[row] == 2);
        CHECK(table->column("isShell").boolAt(row) == true);
        CHECK(numberAt(*table, "halfThickness", row) == Catch::Approx(0.1));
        CHECK(numberAt(*table, "offset", row) == Catch::Approx(0.1));
    }
}
