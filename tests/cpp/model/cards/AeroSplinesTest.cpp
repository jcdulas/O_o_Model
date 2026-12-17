// Checks of the splines of the aeroelastic cards: AeroSurfaceSpline, AeroBeamSpline, their BoxList forms,
// AeroSplineEquation, AeroFiniteSurfaceSpline, AeroFiniteBeamSpline and AeroUserSpline. Each card is read with its
// fields in the places of the format, written back in the small format with its defaults left blank and its
// required continuation line written, and shown to list the references it has (and to follow the renumbering of what it
// names). The values the cards refuse are listed with the field that reports them.

#include "oor/base/text/NumberParser.hpp"
#include "oor/model/cards/aero/aeroBeamSpline/AeroBeamSplineTable.hpp"
#include "oor/model/cards/aero/aeroBeamSplineBoxList/AeroBeamSplineBoxListTable.hpp"
#include "oor/model/cards/aero/aeroFiniteBeamSpline/AeroFiniteBeamSplineTable.hpp"
#include "oor/model/cards/aero/aeroFiniteSurfaceSpline/AeroFiniteSurfaceSplineTable.hpp"
#include "oor/model/cards/aero/aeroSplineEquation/AeroSplineEquationTable.hpp"
#include "oor/model/cards/aero/aeroSurfaceSpline/AeroSurfaceSplineTable.hpp"
#include "oor/model/cards/aero/aeroSurfaceSplineBoxList/AeroSurfaceSplineBoxListTable.hpp"
#include "oor/model/cards/aero/aeroUserSpline/AeroUserSplineTable.hpp"
#include "support/AeroTestSupport.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <string>
#include <vector>

using namespace oor;
using namespace oor::model;
using namespace oor::testing;

namespace
{

// The panel the splines of the tests lie on: 10 boxes, numbered from 211 to 220 (the AeroLiftingPanelProp is not in
// the decks).
const char* const PANEL = "AeroLiftingPanel;211;1;;5;2;;;1;0.;0.;0.;1.;0.;1.;0.;1.\n";

// The structural points an IdList lists: 1 to 3.
const char* const POINTS = "IdList;17;1;2;3\nNode;1\nNode;2\nNode;3\n";

} // namespace

TEST_CASE("the splines are one category, and each type refuses a repeated ID of its own", "[model][cards][aero]")
{
    for (const CardTypeInfo* info :
         {&AeroSurfaceSplineTable::INFO, &AeroBeamSplineTable::INFO, &AeroSplineEquationTable::INFO,
          &AeroSurfaceSplineBoxListTable::INFO, &AeroBeamSplineBoxListTable::INFO, &AeroFiniteSurfaceSplineTable::INFO,
          &AeroFiniteBeamSplineTable::INFO, &AeroUserSplineTable::INFO})
    {
        REQUIRE(info->category == CardCategory::AeroSpline);
        REQUIRE(info->idSpace == base::IdSpace::PerCardType);
    }
    REQUIRE_THROWS_AS(readBulk("AeroSurfaceSpline;2;211;214;219;17\nAeroSurfaceSpline;2;211;214;219;17"),
                      base::DeckError);
    REQUIRE_THROWS_AS(readBulk("AeroUserSpline;71;GROUP;A;B\nAeroUserSpline;71;GROUP;A;B"), base::DeckError);
}

TEST_CASE(
    "an AeroSurfaceSpline has its fields in the places of the format and the defaults of the method, usage "
    "and counts",
    "[model][cards][aero]")
{
    Model model = readBulk(
        "AeroSurfaceSpline;2;211;214;219;17;0.\n"
        "AeroSurfaceSpline;4;112;201;230;15;0.5;FiniteSurfaceSpline;Displacement;12;8\n"
        "AeroSurfaceSpline;5;113;301;301;16;;ThinPlateSpline;Force\n"
        "AeroSurfaceSpline;6;114;401;410;17;;FiniteSurfaceSpline;;;20");
    const AeroSurfaceSplineCard minimal = cardAt<AeroSurfaceSplineTable>(model, 0);
    REQUIRE((minimal.id == 2 && minimal.aeroPanelId == 211 && minimal.firstBox == 214 && minimal.lastBox == 219));
    REQUIRE((minimal.nodeSetId == 17 && minimal.linearFlexibility == 0.0));
    REQUIRE((minimal.method == AeroSurfaceSplineMethod::InfinitePlate && minimal.usage == SplineUsage::Both));
    REQUIRE((minimal.elemCountX == 10 && minimal.elemCountY == 10));
    const AeroSurfaceSplineCard full = cardAt<AeroSurfaceSplineTable>(model, 1);
    REQUIRE((full.id == 4 && full.aeroPanelId == 112 && full.firstBox == 201 && full.lastBox == 230 &&
             full.nodeSetId == 15));
    REQUIRE((full.linearFlexibility == 0.5 && full.method == AeroSurfaceSplineMethod::FinitePlate &&
             full.usage == SplineUsage::Displacement));
    REQUIRE((full.elemCountX == 12 && full.elemCountY == 8));
    // The words are read in either case, and a spline may move a single box.
    const AeroSurfaceSplineCard lower = cardAt<AeroSurfaceSplineTable>(model, 2);
    REQUIRE((lower.method == AeroSurfaceSplineMethod::ThinPlate && lower.usage == SplineUsage::Force));
    REQUIRE((lower.firstBox == 301 && lower.lastBox == 301));
    const AeroSurfaceSplineCard oneCount = cardAt<AeroSurfaceSplineTable>(model, 3);
    REQUIRE((oneCount.elemCountX == 10 && oneCount.elemCountY == 20));
    requireRoundTrip(model);

    // The defaults are blank, and the continuation line appears only when a count is not 10.

    expectInvalid("AeroSurfaceSpline;0;211;214;219;17", "id");
    expectInvalid("AeroSurfaceSpline;2;0;214;219;17", "aeroPanelId");
    expectInvalid("AeroSurfaceSpline;2;211;0;219;17", "firstBox");
    expectInvalid("AeroSurfaceSpline;2;211;214;0;17", "lastBox");
    expectInvalid("AeroSurfaceSpline;2;211;219;214;17", "lastBox"); // the last box is not below the first
    expectInvalid("AeroSurfaceSpline;2;211;214;219", "nodeSetId");
    expectInvalid("AeroSurfaceSpline;2;211;214;219;17;-1.", "linearFlexibility");
    expectInvalid("AeroSurfaceSpline;2;211;214;219;17;;XYZ", "method");
    expectInvalid("AeroSurfaceSpline;2;211;214;219;17;;;SOME", "usage");
    expectInvalid("AeroSurfaceSpline;2;211;214;219;17;;FiniteSurfaceSpline;;0;10", "elemCountX");
    expectInvalid("AeroSurfaceSpline;2;211;214;219;17;;FiniteSurfaceSpline;;10;-2", "elemCountY");
}

TEST_CASE("an AeroSurfaceSpline names an aerodynamic panel or body, two boxes and a set, and follows their renumbering",
          "[model][cards][aero]")
{
    Model model = readBulk(std::string(PANEL) + POINTS + "AeroSurfaceSpline;2;211;214;219;17;0.");
    REQUIRE(unresolvedIn(model) == 1); // the AeroLiftingPanelProp of the panel only
    RecordingVisitor visitor;
    model.table<AeroSurfaceSplineTable>().visitReferences(0, visitor);
    REQUIRE(visitor.fields == std::vector<std::string>{"aeroPanelId", "firstBox", "lastBox", "nodeSetId"});
    REQUIRE(visitor.targets == std::vector<ReferenceTarget>{ReferenceTarget::AeroElement, ReferenceTarget::AeroBox,
                                                            ReferenceTarget::AeroBox, ReferenceTarget::Set});

    // The boxes follow the panel that owns them.
    Renumbering::apply(model, RenumberSpace::AeroElement, Renumbering::offset(1000));
    const AeroSurfaceSplineCard moved = cardAt<AeroSurfaceSplineTable>(model, 0);
    REQUIRE((moved.aeroPanelId == 1211 && moved.firstBox == 1214 && moved.lastBox == 1219));
    Renumbering::apply(model, RenumberSpace::Set, Renumbering::offset(100));
    REQUIRE(cardAt<AeroSurfaceSplineTable>(model, 0).nodeSetId == 117);
}

TEST_CASE("an AeroBeamSpline keeps the sign of its rotational flexibilities and always writes its continuation line",
          "[model][cards][aero]")
{
    Model model = readBulk(
        "AeroBeamSpline;21;9;13;27;64;0.;1.;3;2.\n"
        "AeroBeamSpline;22;801;601;800;1001;;;;0.;0.\n"
        "AeroBeamSpline;23;802;901;928;1002;0.1;2.5;7;-1.;0.5;Force\n"
        "AeroBeamSpline;24;803;31;31;1003");
    const AeroBeamSplineCard example = cardAt<AeroBeamSplineTable>(model, 0);
    REQUIRE((example.id == 21 && example.aeroPanelId == 9 && example.firstBox == 13 && example.lastBox == 27 &&
             example.nodeSetId == 64));
    REQUIRE((example.linearFlexibility == 0.0 && example.bendingTorsionRatio == 1.0 && example.frameId == 3));
    REQUIRE((example.rotationFlexibilityX == 2.0 && example.rotationFlexibilityY == 0.0 &&
             example.usage == SplineUsage::Both)); // a blank rotationFlexibilityY is 0.
    const AeroBeamSplineCard minimal = cardAt<AeroBeamSplineTable>(model, 1);
    REQUIRE((minimal.frameId == 0 && minimal.bendingTorsionRatio == 1.0 && minimal.rotationFlexibilityX == 0.0 &&
             minimal.rotationFlexibilityY == 0.0));
    const AeroBeamSplineCard full = cardAt<AeroBeamSplineTable>(model, 2);
    REQUIRE((full.linearFlexibility == 0.1 && full.bendingTorsionRatio == 2.5 && full.frameId == 7));
    REQUIRE((full.rotationFlexibilityX == -1.0 && full.rotationFlexibilityY == 0.5 &&
             full.usage == SplineUsage::Force)); // a negative value is kept
    const AeroBeamSplineCard single = cardAt<AeroBeamSplineTable>(model, 3);
    REQUIRE((single.firstBox == 31 && single.lastBox == 31 && single.rotationFlexibilityX == 0.0 &&
             single.rotationFlexibilityY == 0.0)); // no continuation
    requireRoundTrip(model);

    // The continuation line is required: the flexibilities are written even when they are zero, and usage is field 12.

    expectInvalid("AeroBeamSpline;0;9;13;27;64", "id");
    expectInvalid("AeroBeamSpline;21;0;13;27;64", "aeroPanelId");
    expectInvalid("AeroBeamSpline;21;9;0;27;64", "firstBox");
    expectInvalid("AeroBeamSpline;21;9;27;13;64", "lastBox"); // the last element is not below the first
    expectInvalid("AeroBeamSpline;21;9;13;27", "nodeSetId");
    expectInvalid("AeroBeamSpline;21;9;13;27;64;-1.", "linearFlexibility");
    expectInvalid("AeroBeamSpline;21;9;13;27;64;;0.", "bendingTorsionRatio");
    expectInvalid("AeroBeamSpline;21;9;13;27;64;;;-1", "frameId");
    expectInvalid("AeroBeamSpline;21;9;13;27;64;;;;;;SOME", "usage");
}

TEST_CASE("an AeroBeamSpline names an aerodynamic panel or body, two boxes, a set and a coordinate system",
          "[model][cards][aero]")
{
    Model model = readBulk(std::string(PANEL) + POINTS +
                           "RectFrameByPoints;3;;0.;0.;0.;0.;0.;1.;1.;0.;0.\n"
                           "AeroBeamSpline;21;211;214;219;17;0.;1.;3;2.\n"
                           "AeroBeamSpline;22;211;211;211;17;;;;0.;0.");
    REQUIRE(unresolvedIn(model) == 1); // the AeroLiftingPanelProp of the panel only
    RecordingVisitor visitor;
    model.table<AeroBeamSplineTable>().visitReferences(0, visitor);
    REQUIRE(visitor.fields == std::vector<std::string>{"aeroPanelId", "firstBox", "lastBox", "nodeSetId", "frameId"});
    REQUIRE(visitor.targets == std::vector<ReferenceTarget>{ReferenceTarget::AeroElement, ReferenceTarget::AeroBox,
                                                            ReferenceTarget::AeroBox, ReferenceTarget::Set,
                                                            ReferenceTarget::Coordinate});
    visitor = RecordingVisitor{};
    model.table<AeroBeamSplineTable>().visitReferences(1, visitor); // the basic coordinate system is not a reference
    REQUIRE(visitor.fields == std::vector<std::string>{"aeroPanelId", "firstBox", "lastBox", "nodeSetId"});

    Renumbering::apply(model, RenumberSpace::AeroElement, Renumbering::offset(1000));
    const AeroBeamSplineCard moved = cardAt<AeroBeamSplineTable>(model, 0);
    REQUIRE((moved.aeroPanelId == 1211 && moved.firstBox == 1214 && moved.lastBox == 1219));
    Renumbering::apply(model, RenumberSpace::Coordinate, Renumbering::offset(10));
    REQUIRE(cardAt<AeroBeamSplineTable>(model, 0).frameId == 13);
    Renumbering::apply(model, RenumberSpace::Set, Renumbering::offset(100));
    REQUIRE(cardAt<AeroBeamSplineTable>(model, 0).nodeSetId == 117);
}

TEST_CASE("an AeroSplineEquation is a constraint on one box component with independent points four fields apart",
          "[model][cards][aero]")
{
    Model model = readBulk(
        "AeroSplineEquation;7400;105;108;4;6;2;1.;;47;3;-1.\n"
        "AeroSplineEquation;7401;108;110;3;6;2;1.;Force;47;3;-1.;51;0;0.5;52;1;2.5\n"
        "AeroSplineEquation;7402;109;111;5;12;2;-1.5;Displacement");
    const AeroSplineEquationCard example = cardAt<AeroSplineEquationTable>(model, 0);
    REQUIRE((example.id == 7400 && example.aeroPanelId == 105 && example.boxId == 108 && example.component == 4));
    REQUIRE(example.usage == SplineUsage::Both);
    REQUIRE(example.points == std::vector<AeroSplineEquationPoint>{{6, 2, 1.0}, {47, 3, -1.0}});
    // The groups start at fields 5, 9, 13 and 17; the fourth field of the first is usage and the others are blank
    // cells.
    const AeroSplineEquationCard many = cardAt<AeroSplineEquationTable>(model, 1);
    REQUIRE(many.usage == SplineUsage::Force);
    REQUIRE(many.points == std::vector<AeroSplineEquationPoint>{
                               {6, 2, 1.0}, {47, 3, -1.0}, {51, 0, 0.5}, {52, 1, 2.5}}); // 51 is a scalar point
    const AeroSplineEquationCard single = cardAt<AeroSplineEquationTable>(model, 2);
    REQUIRE((single.usage == SplineUsage::Displacement &&
             single.points == std::vector<AeroSplineEquationPoint>{{12, 2, -1.5}}));
    requireRoundTrip(model);

    expectInvalid("AeroSplineEquation;0;105;108;4;6;2;1.", "id");
    expectInvalid("AeroSplineEquation;7400;0;108;4;6;2;1.", "aeroPanelId");
    expectInvalid("AeroSplineEquation;7400;105;0;4;6;2;1.", "boxId");
    expectInvalid("AeroSplineEquation;7400;105;108;7;6;2;1.", "component");
    expectInvalid("AeroSplineEquation;7400;105;108;0;6;2;1.", "component");
    expectInvalid("AeroSplineEquation;7400;105;108;4", "node1"); // at least one independent point
    expectInvalid("AeroSplineEquation;7400;105;108;4;0;2;1.", "node1");
    expectInvalid("AeroSplineEquation;7400;105;108;4;6;;1.", "components1");
    expectInvalid("AeroSplineEquation;7400;105;108;4;6;7;1.", "components1");
    expectInvalid("AeroSplineEquation;7400;105;108;4;6;2", "coefficient1"); // a group is complete or blank
    expectInvalid("AeroSplineEquation;7400;105;108;4;6;2;1.;SOME", "usage");
    expectInvalid("AeroSplineEquation;7400;105;108;4;6;2;1.;;47;8;-1.", "components");
    expectInvalid("AeroSplineEquation;7400;105;108;4;6;2;1.;;47;3", "coefficients");
}

TEST_CASE("an AeroSplineEquation names an aerodynamic panel or body, a box and its independent points",
          "[model][cards][aero]")
{
    Model model = readBulk(std::string(PANEL) + "Node;6\nNode;47\nAeroSplineEquation;7400;211;214;4;6;2;1.;;47;3;-1.");
    REQUIRE(unresolvedIn(model) == 1); // the AeroLiftingPanelProp of the panel only
    RecordingVisitor visitor;
    model.table<AeroSplineEquationTable>().visitReferences(0, visitor);
    REQUIRE(visitor.fields == std::vector<std::string>{"aeroPanelId", "boxId", "nodes", "nodes"});
    REQUIRE(visitor.targets == std::vector<ReferenceTarget>{ReferenceTarget::AeroElement, ReferenceTarget::AeroBox,
                                                            ReferenceTarget::ScalarOrGridPoint,
                                                            ReferenceTarget::ScalarOrGridPoint});

    Renumbering::apply(model, RenumberSpace::AeroElement, Renumbering::offset(1000));
    const AeroSplineEquationCard moved = cardAt<AeroSplineEquationTable>(model, 0);
    REQUIRE((moved.aeroPanelId == 1211 && moved.boxId == 1214));
    Renumbering::apply(model, RenumberSpace::Node, Renumbering::offset(1000));
    const AeroSplineEquationCard renumbered = cardAt<AeroSplineEquationTable>(model, 0);
    REQUIRE((renumbered.points[0].node == 1006 && renumbered.points[1].node == 1047));
    REQUIRE((renumbered.points[0].component == 2 &&
             renumbered.points[1].coefficient == -1.0)); // only the points are renumbered
}

TEST_CASE(
    "an AeroSurfaceSplineBoxList lists its boxes in an AeroBoxList and has the radial interpolation spline of the "
    "format",
    "[model][cards][aero]")
{
    Model model = readBulk(
        "AeroSurfaceSplineBoxList;31;211;214;17;0.;InfinitePlateSpline\n"
        "AeroSurfaceSplineBoxList;32;112;116;15;0.2;FiniteSurfaceSpline;Displacement;12;8\n"
        "AeroSurfaceSplineBoxList;33;113;117;16;0.;RigidSurfaceSpline;Force;;;WendlandFunction0;2.5\n"
        "AeroSurfaceSplineBoxList;34;114;118;17;;RigidSurfaceSpline;;;;;1.5\n"
        "AeroSurfaceSplineBoxList;35;115;119;18;;ThinPlateSpline\n"
        "AeroSurfaceSplineBoxList;36;116;120;19;;InfinitePlateSpline;;;;WendlandFunction0;2.5");
    const AeroSurfaceSplineBoxListCard example = cardAt<AeroSurfaceSplineBoxListTable>(model, 0);
    REQUIRE(
        (example.id == 31 && example.aeroPanelId == 211 && example.aeroBoxListId == 214 && example.nodeSetId == 17));
    REQUIRE((example.linearFlexibility == 0.0 && example.method == AeroSurfaceSplineBoxListMethod::InfinitePlate &&
             example.usage == SplineUsage::Both));
    REQUIRE((example.elemCountX == 10 && example.elemCountY == 10 &&
             example.functionKind == SplineRadialFunction::Wendland2));
    REQUIRE(!example.coreRadius);
    const AeroSurfaceSplineBoxListCard finite = cardAt<AeroSurfaceSplineBoxListTable>(model, 1);
    REQUIRE((finite.linearFlexibility == 0.2 && finite.method == AeroSurfaceSplineBoxListMethod::FinitePlate &&
             finite.usage == SplineUsage::Displacement));
    REQUIRE((finite.elemCountX == 12 && finite.elemCountY == 8));
    const AeroSurfaceSplineBoxListCard radial = cardAt<AeroSurfaceSplineBoxListTable>(model, 2);
    REQUIRE(
        (radial.method == AeroSurfaceSplineBoxListMethod::RadialInterpolation && radial.usage == SplineUsage::Force));
    REQUIRE((radial.functionKind == SplineRadialFunction::Wendland0 && radial.coreRadius == 2.5));
    const AeroSurfaceSplineBoxListCard defaultFunction = cardAt<AeroSurfaceSplineBoxListTable>(model, 3);
    REQUIRE((defaultFunction.functionKind == SplineRadialFunction::Wendland2 && defaultFunction.coreRadius == 1.5));
    REQUIRE(cardAt<AeroSurfaceSplineBoxListTable>(model, 4).method == AeroSurfaceSplineBoxListMethod::ThinPlate);
    // The radial fields are kept on a card whose method ignores them.
    const AeroSurfaceSplineBoxListCard ignored = cardAt<AeroSurfaceSplineBoxListTable>(model, 5);
    REQUIRE((ignored.method == AeroSurfaceSplineBoxListMethod::InfinitePlate &&
             ignored.functionKind == SplineRadialFunction::Wendland0));
    REQUIRE(ignored.coreRadius == 2.5);
    requireRoundTrip(model);

    // Field 4 is a blank cell; the continuation line has the counts, then functionKind and coreRadius.

    expectInvalid("AeroSurfaceSplineBoxList;0;211;214;17", "id");
    expectInvalid("AeroSurfaceSplineBoxList;31;0;214;17", "aeroPanelId");
    expectInvalid("AeroSurfaceSplineBoxList;31;211;0;17", "aeroBoxListId");
    expectInvalid("AeroSurfaceSplineBoxList;31;211;214;0", "nodeSetId");
    expectInvalid("AeroSurfaceSplineBoxList;31;211;214;17;-1.", "linearFlexibility");
    expectInvalid("AeroSurfaceSplineBoxList;31;211;214;17;;XYZ", "method");
    expectInvalid("AeroSurfaceSplineBoxList;31;211;214;17;;;SOME", "usage");
    expectInvalid("AeroSurfaceSplineBoxList;31;211;214;17;;FiniteSurfaceSpline;;0;10", "elemCountX");
    expectInvalid("AeroSurfaceSplineBoxList;31;211;214;17;;FiniteSurfaceSpline;;10;0", "elemCountY");
    expectInvalid("AeroSurfaceSplineBoxList;31;211;214;17;;RigidSurfaceSpline",
                  "coreRadius"); // the radius of support has no default
    expectInvalid("AeroSurfaceSplineBoxList;31;211;214;17;;RigidSurfaceSpline;;;;;0.", "coreRadius");
    expectInvalid("AeroSurfaceSplineBoxList;31;211;214;17;;RigidSurfaceSpline;;;;WF1;2.", "functionKind");
}

TEST_CASE(
    "an AeroSurfaceSplineBoxList names an aerodynamic panel or body, an AeroBoxList and a set, and follows their "
    "renumbering",
    "[model][cards][aero]")
{
    Model model =
        readBulk(std::string(PANEL) + POINTS +
                 "AeroBoxList;214;214;Through;219\nAeroSurfaceSplineBoxList;31;211;214;17;0.;InfinitePlateSpline");
    REQUIRE(unresolvedIn(model) == 1); // the AeroLiftingPanelProp of the panel only
    RecordingVisitor visitor;
    model.table<AeroSurfaceSplineBoxListTable>().visitReferences(0, visitor);
    REQUIRE(visitor.fields == std::vector<std::string>{"aeroPanelId", "aeroBoxListId", "nodeSetId"});
    // the format of AeroSurfaceSplineBoxList: aerodynamic panel or body is the aerodynamic component, an aerodynamic
    // panel or body panel or the component of an aerodynamic mesh.
    REQUIRE(visitor.targets == std::vector<ReferenceTarget>{ReferenceTarget::AeroPanelOrComponent,
                                                            ReferenceTarget::AeroList, ReferenceTarget::Set});

    Renumbering::apply(model, RenumberSpace::AeroList, Renumbering::offset(100));
    REQUIRE(cardAt<AeroSurfaceSplineBoxListTable>(model, 0).aeroBoxListId == 314);
    Renumbering::apply(model, RenumberSpace::AeroElement, Renumbering::offset(1000));
    REQUIRE(cardAt<AeroSurfaceSplineBoxListTable>(model, 0).aeroPanelId == 1211);
    Renumbering::apply(model, RenumberSpace::Set, Renumbering::offset(100));
    REQUIRE(cardAt<AeroSurfaceSplineBoxListTable>(model, 0).nodeSetId == 117);
}

TEST_CASE(
    "an AeroSurfaceSplineBoxList may name the component of the AeroQuad4 of an aerodynamic mesh, which no renumbering "
    "moves",
    "[model][cards][aero]")
{
    Model model = readBulk(std::string(POINTS) +
                           "AeroNode;501;;0.;0.;0.\n"
                           "AeroNode;502;;1.;0.;0.\n"
                           "AeroNode;503;;1.;1.;0.\n"
                           "AeroNode;504;;0.;1.;0.\n"
                           "AeroQuad4;601;7;501;502;503;504\n"
                           "AeroBoxList;214;501;Through;504\n"
                           "AeroSurfaceSplineBoxList;31;7;214;17;0.;InfinitePlateSpline");
    REQUIRE(unresolvedIn(model) == 0);
    Renumbering::apply(model, RenumberSpace::AeroElement, Renumbering::offset(1000));
    REQUIRE(cardAt<AeroSurfaceSplineBoxListTable>(model, 0).aeroPanelId == 7);
    Model missing = readBulk(
        std::string(POINTS) +
        "AeroNode;501;;0.;0.;0.\nAeroBoxList;214;501\nAeroSurfaceSplineBoxList;31;7;214;17;0.;InfinitePlateSpline");
    REQUIRE(unresolvedIn(missing) == 1);
}

TEST_CASE(
    "an AeroBeamSplineBoxList ignores its unused fields, keeps the sign of its flexibilities and has the radial spline",
    "[model][cards][aero]")
{
    Model model = readBulk(
        "AeroBeamSplineBoxList;41;9;13;64;;;3;2.;;Both\n"
        "AeroBeamSplineBoxList;42;108001;1;29;0.;1.;101;-1.;-1.;Both\n"
        "AeroBeamSplineBoxList;43;109001;4;33;0.5;2.;9;-1.;0.25;Force;RigidSurfaceSpline;WendlandFunction0;3.5\n"
        "AeroBeamSplineBoxList;44;110001;2;34;;;;0.;0.\n"
        "AeroBeamSplineBoxList;45;111001;5;35;;;1;1.;1.;;RigidSurfaceSpline;;2.");
    const AeroBeamSplineBoxListCard example = cardAt<AeroBeamSplineBoxListTable>(model, 0);
    REQUIRE((example.id == 41 && example.aeroPanelId == 9 && example.aeroBoxListId == 13 && example.nodeSetId == 64));
    REQUIRE((example.linearFlexibility == 0.0 && example.bendingTorsionRatio == 1.0 && example.frameId == 3));
    REQUIRE((example.rotationFlexibilityX == 2.0 && example.rotationFlexibilityY == 0.0 &&
             example.usage == SplineUsage::Both)); // a blank rotationFlexibilityY is 0.
    REQUIRE((example.method == AeroBeamSplineBoxListMethod::Beam &&
             example.functionKind == SplineRadialFunction::Wendland2));
    REQUIRE(!example.coreRadius);
    const AeroBeamSplineBoxListCard unused = cardAt<AeroBeamSplineBoxListTable>(model, 1);
    REQUIRE((unused.aeroPanelId == 108001 && unused.frameId == 101 && unused.rotationFlexibilityX == -1.0 &&
             unused.rotationFlexibilityY == -1.0));
    REQUIRE((unused.usage == SplineUsage::Both && unused.method == AeroBeamSplineBoxListMethod::Beam));
    const AeroBeamSplineBoxListCard full = cardAt<AeroBeamSplineBoxListTable>(model, 2);
    REQUIRE((full.linearFlexibility == 0.5 && full.bendingTorsionRatio == 2.0 && full.frameId == 9 &&
             full.rotationFlexibilityX == -1.0 && full.rotationFlexibilityY == 0.25));
    REQUIRE((full.usage == SplineUsage::Force && full.method == AeroBeamSplineBoxListMethod::RadialInterpolation));
    REQUIRE((full.functionKind == SplineRadialFunction::Wendland0 && full.coreRadius == 3.5));
    const AeroBeamSplineBoxListCard minimal = cardAt<AeroBeamSplineBoxListTable>(model, 3);
    REQUIRE((minimal.frameId == 0 && minimal.rotationFlexibilityX == 0.0 && minimal.rotationFlexibilityY == 0.0 &&
             minimal.method == AeroBeamSplineBoxListMethod::Beam));
    const AeroBeamSplineBoxListCard radial = cardAt<AeroBeamSplineBoxListTable>(model, 4);
    REQUIRE((radial.method == AeroBeamSplineBoxListMethod::RadialInterpolation && radial.coreRadius == 2.0 &&
             radial.frameId == 1));
    REQUIRE(radial.functionKind == SplineRadialFunction::Wendland2);
    requireRoundTrip(model);

    // The continuation line is required: rotationFlexibilityX and rotationFlexibilityY are written even when zero;
    // usage, method, functionKind and coreRadius are fields 12, 13, 15 and 16.

    expectInvalid("AeroBeamSplineBoxList;0;9;13;64", "id");
    expectInvalid("AeroBeamSplineBoxList;41;0;13;64", "aeroPanelId");
    expectInvalid("AeroBeamSplineBoxList;41;9;0;64", "aeroBoxListId");
    expectInvalid("AeroBeamSplineBoxList;41;9;13;0", "nodeSetId");
    expectInvalid("AeroBeamSplineBoxList;41;9;13;64;-1.", "linearFlexibility");
    expectInvalid("AeroBeamSplineBoxList;41;9;13;64;;0.", "bendingTorsionRatio");
    expectInvalid("AeroBeamSplineBoxList;41;9;13;64;;;-1", "frameId");
    expectInvalid("AeroBeamSplineBoxList;41;9;13;64;;;;0.;0.;SOME", "usage");
    expectInvalid("AeroBeamSplineBoxList;41;9;13;64;;;;0.;0.;;SPIRAL", "method");
    expectInvalid("AeroBeamSplineBoxList;41;9;13;64;;;;0.;0.;;;WF1", "functionKind");
    expectInvalid("AeroBeamSplineBoxList;41;9;13;64;;;;0.;0.;;RigidSurfaceSpline",
                  "coreRadius"); // the radius of support has no default
    expectInvalid("AeroBeamSplineBoxList;41;9;13;64;;;;0.;0.;;RigidSurfaceSpline;;-2.", "coreRadius");
}

TEST_CASE("an AeroBeamSplineBoxList names an aerodynamic panel or body, an AeroBoxList, a set and a coordinate system",
          "[model][cards][aero]")
{
    Model model = readBulk(std::string(PANEL) + POINTS +
                           "RectFrameByPoints;3;;0.;0.;0.;0.;0.;1.;1.;0.;0.\n"
                           "AeroBoxList;214;214;Through;219\n"
                           "AeroBeamSplineBoxList;41;211;214;17;;;3;1.;1.");
    REQUIRE(unresolvedIn(model) == 1); // the AeroLiftingPanelProp of the panel only
    RecordingVisitor visitor;
    model.table<AeroBeamSplineBoxListTable>().visitReferences(0, visitor);
    REQUIRE(visitor.fields == std::vector<std::string>{"aeroPanelId", "aeroBoxListId", "nodeSetId", "frameId"});
    REQUIRE(visitor.targets == std::vector<ReferenceTarget>{ReferenceTarget::AeroElement, ReferenceTarget::AeroList,
                                                            ReferenceTarget::Set, ReferenceTarget::Coordinate});

    Renumbering::apply(model, RenumberSpace::AeroList, Renumbering::offset(100));
    REQUIRE(cardAt<AeroBeamSplineBoxListTable>(model, 0).aeroBoxListId == 314);
    Renumbering::apply(model, RenumberSpace::Coordinate, Renumbering::offset(10));
    REQUIRE(cardAt<AeroBeamSplineBoxListTable>(model, 0).frameId == 13);
}

TEST_CASE("an AeroFiniteSurfaceSpline needs a surfaceElemListId unless the surface is the aerodynamic panel",
          "[model][cards][aero]")
{
    Model model = readBulk(
        "AeroFiniteSurfaceSpline;51;9;13;64;;FiniteSurfaceSpline6;Displacement;AeroMesh;3;5;5;VibrationSimple6\n"
        "AeroFiniteSurfaceSpline;52;8;13;61\n"
        "AeroFiniteSurfaceSpline;53;9;14;62;0.1;FiniteSurfaceSpline3;Force;Structure;15;5;6;VibrationSimple3;0.2;"
        "CircularBias;4;50.;6;0.5\n"
        "AeroFiniteSurfaceSpline;54;;16;63;;;;AeroMesh;17");
    const AeroFiniteSurfaceSplineCard example = cardAt<AeroFiniteSurfaceSplineTable>(model, 0);
    REQUIRE((example.id == 51 && example.aeroPanelId == 9 && example.aeroBoxListId == 13 && example.nodeSetId == 64));
    REQUIRE((example.linearFlexibility == 0.0 &&
             example.method == AeroFiniteSurfaceSplineMethod::TranslationsAndRotations));
    REQUIRE((example.usage == SplineUsage::Displacement &&
             example.surfaceKind == AeroFiniteSurfaceSplineSurfaceType::Aero));
    REQUIRE((example.surfaceElemListId == 3 && example.independentPointCount == 5 && example.dependentPointCount == 5));
    REQUIRE((example.surfaceMethod == AeroFiniteSurfaceSplineSurfaceMethod::TranslationsAndRotations &&
             example.rotationFlexibility == 0.0));
    REQUIRE((example.connectionMethod == AeroFiniteSurfaceSplineConnection::NodalProximity && example.nodeCount == 1));
    REQUIRE((example.projectionTolerance == 100.0 && example.cycleCount == 3 && example.augmentationWeight == 0.0));
    const AeroFiniteSurfaceSplineCard minimal = cardAt<AeroFiniteSurfaceSplineTable>(model, 1);
    REQUIRE((minimal.surfaceElemListId == 0 && minimal.independentPointCount == 3 && minimal.dependentPointCount == 3 &&
             minimal.usage == SplineUsage::Both));
    const AeroFiniteSurfaceSplineCard full = cardAt<AeroFiniteSurfaceSplineTable>(model, 2);
    REQUIRE(
        (full.aeroPanelId == 9 && full.aeroBoxListId == 14 && full.nodeSetId == 62 && full.linearFlexibility == 0.1));
    REQUIRE((full.method == AeroFiniteSurfaceSplineMethod::Translations && full.usage == SplineUsage::Force));
    REQUIRE((full.surfaceKind == AeroFiniteSurfaceSplineSurfaceType::Struc && full.surfaceElemListId == 15 &&
             full.independentPointCount == 5 && full.dependentPointCount == 6));
    REQUIRE(
        (full.surfaceMethod == AeroFiniteSurfaceSplineSurfaceMethod::Translations && full.rotationFlexibility == 0.2));
    REQUIRE((full.connectionMethod == AeroFiniteSurfaceSplineConnection::CircularBias && full.nodeCount == 4));
    REQUIRE((full.projectionTolerance == 50.0 && full.cycleCount == 6 && full.augmentationWeight == 0.5));
    const AeroFiniteSurfaceSplineCard mesh = cardAt<AeroFiniteSurfaceSplineTable>(
        model, 3); // an aerodynamic mesh: no aerodynamic panel or body, the surface is listed
    REQUIRE(
        (mesh.aeroPanelId == 0 && mesh.aeroBoxListId == 16 && mesh.nodeSetId == 63 && mesh.surfaceElemListId == 17));
    requireRoundTrip(model);

    expectInvalid("AeroFiniteSurfaceSpline;0;9;13;64", "id");
    expectInvalid("AeroFiniteSurfaceSpline;51;-1;13;64", "aeroPanelId");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;0;64", "aeroBoxListId");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;0", "nodeSetId");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;-1.", "linearFlexibility");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;FPS4", "method");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;;SOME", "usage");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;;;SURFACE", "surfaceKind");
    expectInvalid("AeroFiniteSurfaceSpline;51;;13;64",
                  "surfaceElemListId"); // no aerodynamic panel or body to stand for the surface
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;;;Structure",
                  "surfaceElemListId"); // a structural surface is always listed
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;;;;2;0", "independentPointCount");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;;;;;;0", "dependentPointCount");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;;;;;;;VS9", "surfaceMethod");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;;;;;;;;-1.", "rotationFlexibility");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;;;;;;;;;SPIRAL", "connectionMethod");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;;;;;;;;;CircularBias;0", "nodeCount");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;;;;;;;;;CircularBias;2;50.;0", "cycleCount");
    expectInvalid("AeroFiniteSurfaceSpline;51;9;13;64;;;;;;;;;;CircularBias;2;50.;3;-0.5", "augmentationWeight");
}

TEST_CASE("an AeroFiniteSurfaceSpline names an aerodynamic panel or body, two AeroBoxList cards and a set",
          "[model][cards][aero]")
{
    Model model = readBulk(std::string(PANEL) + POINTS +
                           "AeroBoxList;12;214;Through;219\n"
                           "AeroBoxList;2;211;Through;213\n"
                           "AeroFiniteSurfaceSpline;51;211;12;17;;;;AeroMesh;2\n"
                           "AeroFiniteSurfaceSpline;52;;12;17;;;;;2");
    REQUIRE(unresolvedIn(model) == 1); // the AeroLiftingPanelProp of the panel only
    RecordingVisitor visitor;
    model.table<AeroFiniteSurfaceSplineTable>().visitReferences(0, visitor);
    REQUIRE(visitor.fields ==
            std::vector<std::string>{"aeroPanelId", "aeroBoxListId", "nodeSetId", "surfaceElemListId"});
    REQUIRE(visitor.targets == std::vector<ReferenceTarget>{ReferenceTarget::AeroElement, ReferenceTarget::AeroList,
                                                            ReferenceTarget::Set, ReferenceTarget::AeroList});
    visitor = RecordingVisitor{};
    model.table<AeroFiniteSurfaceSplineTable>().visitReferences(
        1, visitor); // a blank aerodynamic panel or body is not a reference
    REQUIRE(visitor.fields == std::vector<std::string>{"aeroBoxListId", "nodeSetId", "surfaceElemListId"});

    Renumbering::apply(model, RenumberSpace::AeroList, Renumbering::offset(100));
    REQUIRE((cardAt<AeroFiniteSurfaceSplineTable>(model, 0).aeroBoxListId == 112 &&
             cardAt<AeroFiniteSurfaceSplineTable>(model, 0).surfaceElemListId == 102));
}

TEST_CASE("an AeroFiniteBeamSpline may leave its aerodynamic panel or body blank and has the defaults of its beam",
          "[model][cards][aero]")
{
    Model model = readBulk(
        "AeroFiniteBeamSpline;61;9;13;64;;;3;Both;FiniteBeamSpline6\n"
        "AeroFiniteBeamSpline;62;;13;61\n"
        "AeroFiniteBeamSpline;63;9;14;62;0.1;2.5;4;Force;FiniteBeamSpline3;0.2;1.5;0.05");
    const AeroFiniteBeamSplineCard example = cardAt<AeroFiniteBeamSplineTable>(model, 0);
    REQUIRE((example.id == 61 && example.aeroPanelId == 9 && example.aeroBoxListId == 13 && example.nodeSetId == 64 &&
             example.frameId == 3));
    REQUIRE(
        (example.usage == SplineUsage::Both && example.method == AeroFiniteBeamSplineMethod::TranslationsAndRotations));
    REQUIRE((example.linearFlexibility == 0.0 && example.bendingTorsionRatio == 1.0 &&
             example.rotationFlexibility == 0.0 && example.bendingExtensionRatio == 1.0));
    REQUIRE(example.minBeamLengthRatio == 0.01);
    const AeroFiniteBeamSplineCard minimal = cardAt<AeroFiniteBeamSplineTable>(model, 1);
    REQUIRE(
        (minimal.aeroPanelId == 0 && minimal.aeroBoxListId == 13 && minimal.nodeSetId == 61 && minimal.frameId == 0));
    const AeroFiniteBeamSplineCard full = cardAt<AeroFiniteBeamSplineTable>(model, 2);
    REQUIRE((full.aeroPanelId == 9 && full.linearFlexibility == 0.1 && full.bendingTorsionRatio == 2.5 &&
             full.frameId == 4));
    REQUIRE((full.usage == SplineUsage::Force && full.method == AeroFiniteBeamSplineMethod::Translations));
    REQUIRE((full.rotationFlexibility == 0.2 && full.bendingExtensionRatio == 1.5 && full.minBeamLengthRatio == 0.05));
    requireRoundTrip(model);

    expectInvalid("AeroFiniteBeamSpline;0;9;13;64", "id");
    expectInvalid("AeroFiniteBeamSpline;61;-1;13;64", "aeroPanelId");
    expectInvalid("AeroFiniteBeamSpline;61;9;0;64", "aeroBoxListId");
    expectInvalid("AeroFiniteBeamSpline;61;9;13;0", "nodeSetId");
    expectInvalid("AeroFiniteBeamSpline;61;9;13;64;-1.", "linearFlexibility");
    expectInvalid("AeroFiniteBeamSpline;61;9;13;64;;0.", "bendingTorsionRatio");
    expectInvalid("AeroFiniteBeamSpline;61;9;13;64;;;-2", "frameId");
    expectInvalid("AeroFiniteBeamSpline;61;9;13;64;;;;SOME", "usage");
    expectInvalid("AeroFiniteBeamSpline;61;9;13;64;;;;;FBS4", "method");
    expectInvalid("AeroFiniteBeamSpline;61;9;13;64;;;;;;-1.", "rotationFlexibility");
    expectInvalid("AeroFiniteBeamSpline;61;9;13;64;;;;;;;0.", "bendingExtensionRatio");
    expectInvalid("AeroFiniteBeamSpline;61;9;13;64;;;;;;;;0.", "minBeamLengthRatio");
}

TEST_CASE("an AeroFiniteBeamSpline names an aerodynamic panel or body, an AeroBoxList, a set and a coordinate system",
          "[model][cards][aero]")
{
    Model model = readBulk(std::string(PANEL) + POINTS +
                           "RectFrameByPoints;3;;0.;0.;0.;0.;0.;1.;1.;0.;0.\n"
                           "AeroBoxList;214;214;Through;219\n"
                           "AeroFiniteBeamSpline;61;211;214;17;;;3\n"
                           "AeroFiniteBeamSpline;62;;214;17");
    REQUIRE(unresolvedIn(model) == 1); // the AeroLiftingPanelProp of the panel only
    RecordingVisitor visitor;
    model.table<AeroFiniteBeamSplineTable>().visitReferences(0, visitor);
    REQUIRE(visitor.fields == std::vector<std::string>{"aeroPanelId", "aeroBoxListId", "nodeSetId", "frameId"});
    REQUIRE(visitor.targets == std::vector<ReferenceTarget>{ReferenceTarget::AeroElement, ReferenceTarget::AeroList,
                                                            ReferenceTarget::Set, ReferenceTarget::Coordinate});
    visitor = RecordingVisitor{};
    model.table<AeroFiniteBeamSplineTable>().visitReferences(
        1, visitor); // a blank aerodynamic panel or body and the basic system are not references
    REQUIRE(visitor.fields == std::vector<std::string>{"aeroBoxListId", "nodeSetId"});

    Renumbering::apply(model, RenumberSpace::AeroList, Renumbering::offset(100));
    REQUIRE((cardAt<AeroFiniteBeamSplineTable>(model, 0).aeroBoxListId == 314 &&
             cardAt<AeroFiniteBeamSplineTable>(model, 1).aeroBoxListId == 314));
    Renumbering::apply(model, RenumberSpace::Coordinate, Renumbering::offset(10));
    REQUIRE(cardAt<AeroFiniteBeamSplineTable>(model, 0).frameId == 13);
}

TEST_CASE("an AeroUserSpline names its components, which are labels, and the data of its program",
          "[model][cards][aero]")
{
    Model model = readBulk(
        "AeroUserSpline;71;SPGROUPA;SKINDP;SKINIP;;;Both;101;201;301\n"
        "AeroUserSpline;72;USRSPL;;;PANLDE;PANLIE\n"
        "AeroUserSpline;73;SPGROUPB;GRIDD;GRIDI;ELEMD;ELEMI;Force;102;202;302\n"
        "AeroUserSpline;74;SPGROUPC;gwd;GWI;;;Displacement");
    const AeroUserSplineCard example = cardAt<AeroUserSplineTable>(model, 0);
    REQUIRE((example.id == 71 && example.groupName == "SPGROUPA" && example.dependentNodeComponent == "SKINDP"));
    REQUIRE((example.independentNodeComponent == "SKINIP" && example.dependentElemComponent.empty() &&
             example.independentElemComponent.empty()));
    REQUIRE((example.usage == SplineUsage::Both && example.aeroBoxListId == 101 && example.factorListId == 201));
    REQUIRE(example.labelListId == 301);
    const AeroUserSplineCard elements = cardAt<AeroUserSplineTable>(model, 1);
    REQUIRE((elements.groupName == "USRSPL" && elements.dependentNodeComponent.empty() &&
             elements.independentNodeComponent.empty()));
    REQUIRE((elements.dependentElemComponent == "PANLDE" && elements.independentElemComponent == "PANLIE"));
    REQUIRE((elements.aeroBoxListId == 0 && elements.factorListId == 0 && elements.labelListId == 0));
    const AeroUserSplineCard full = cardAt<AeroUserSplineTable>(model, 2);
    REQUIRE((full.dependentNodeComponent == "GRIDD" && full.independentNodeComponent == "GRIDI" &&
             full.dependentElemComponent == "ELEMD" && full.independentElemComponent == "ELEMI"));
    REQUIRE((full.usage == SplineUsage::Force && full.aeroBoxListId == 102 && full.factorListId == 202 &&
             full.labelListId == 302));
    REQUIRE((cardAt<AeroUserSplineTable>(model, 3).dependentNodeComponent == "gwd")); // a name is kept as it is written
    REQUIRE(cardAt<AeroUserSplineTable>(model, 3).usage == SplineUsage::Displacement);
    requireRoundTrip(model);

    expectInvalid("AeroUserSpline;0;SPGROUPA;SKINDP;SKINIP", "id");
    expectInvalid("AeroUserSpline;71;;SKINDP;SKINIP", "groupName");
    requireLiteralRoundTrip("AeroUserSpline;71;SPGROUPAB;SKINDP;SKINIP", "SPGROUPAB");
    requireLiteralRoundTrip("AeroUserSpline;71;SPGROUPA;SKINDP;Long mixedCase.label", "Long mixedCase.label");
    expectInvalid("AeroUserSpline;71;SPGROUPA;;SKINIP",
                  "dependentNodeComponent"); // the dependent mesh has neither points nor elements
    expectInvalid("AeroUserSpline;71;SPGROUPA;SKINDP", "independentNodeComponent"); // the independent mesh has neither
    expectInvalid("AeroUserSpline;71;SPGROUPA;SKINDP;SKINIP;;;SOME", "usage");
    expectInvalid("AeroUserSpline;71;SPGROUPA;SKINDP;SKINIP;;;;-1", "aeroBoxListId");
}

TEST_CASE(
    "an AeroUserSpline names an AeroBoxList and an AeroFactorList; the components and the AeroLabelList are not "
    "references",
    "[model][cards][aero]")
{
    Model model = readBulk(
        "AeroBoxList;101;1;2\n"
        "AeroFactorList;201;0.;1.\n"
        "AeroUserSpline;71;SPGROUPA;SKINDP;SKINIP;;;Both;101;201;301\n"
        "AeroUserSpline;72;USRSPL;;;PANLDE;PANLIE");
    REQUIRE(unresolvedIn(model) == 0);
    RecordingVisitor visitor;
    model.table<AeroUserSplineTable>().visitReferences(0, visitor);
    REQUIRE(visitor.fields == std::vector<std::string>{"aeroBoxListId", "factorListId"});
    REQUIRE(visitor.targets == std::vector<ReferenceTarget>{ReferenceTarget::AeroList, ReferenceTarget::AeroFactor});
    visitor = RecordingVisitor{};
    model.table<AeroUserSplineTable>().visitReferences(1, visitor);
    REQUIRE(visitor.fields.empty());

    Renumbering::apply(model, RenumberSpace::AeroList, Renumbering::offset(100));
    Renumbering::apply(model, RenumberSpace::AeroFactor, Renumbering::offset(1000));
    const AeroUserSplineCard moved = cardAt<AeroUserSplineTable>(model, 0);
    REQUIRE((moved.aeroBoxListId == 201 && moved.factorListId == 1201));
    REQUIRE((moved.labelListId == 301 && moved.dependentNodeComponent == "SKINDP")); // the plain ID and the labels stay
}
