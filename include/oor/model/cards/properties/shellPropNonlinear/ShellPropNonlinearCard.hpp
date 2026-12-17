#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/ShellExtensionWords.hpp"

#include <array>

namespace oor::model
{

// The rows of the tables of the format for each keyword line, from the elements the keyword names: ThreeNodeElems the
// triangle with three grids, FourNodeElems the quadrilateral with four, SixNodeElems the triangle with six,
// EightNodeElems the quadrilateral with eight. A row pairs a behaviour with an integration scheme; the first row of
// each list is the default of the line (the underlined one of the format, which is also the default of its behavior<i>
// and integration<i> fields). The structural table has the thick shell ThickShell (Linear and LinearReducedHourglass on
// the four-node quadrilateral, QuadraticReduced on the eight-node one), the thin shell ThinShell
// (LinearDiscreteKirchhoff on the triangle and the quadrilateral) and the membrane Membrane (Linear on the three- and
// four-node elements, Quadratic on the six- and eight-node ones); the heat table has ThickShell with Linear or
// Quadratic, and Membrane. The format
//  lists no ThickShell row for a triangle with three grids.
inline constexpr std::array<ShellWords, 2> SHELL_PROP_NONLINEAR_C3_STRUCTURAL{
    ShellWords{ShellBehavior::ThinShell, ShellIntegration::LinearDiscreteKirchhoff},
    ShellWords{ShellBehavior::Membrane, ShellIntegration::Linear}};
inline constexpr std::array<ShellWords, 4> SHELL_PROP_NONLINEAR_C4_STRUCTURAL{
    ShellWords{ShellBehavior::ThickShell, ShellIntegration::Linear},
    ShellWords{ShellBehavior::ThickShell, ShellIntegration::LinearReducedHourglass},
    ShellWords{ShellBehavior::ThinShell, ShellIntegration::LinearDiscreteKirchhoff},
    ShellWords{ShellBehavior::Membrane, ShellIntegration::Linear}};
inline constexpr std::array<ShellWords, 1> SHELL_PROP_NONLINEAR_C6_STRUCTURAL{
    ShellWords{ShellBehavior::Membrane, ShellIntegration::Quadratic}};
inline constexpr std::array<ShellWords, 2> SHELL_PROP_NONLINEAR_C8_STRUCTURAL{
    ShellWords{ShellBehavior::ThickShell, ShellIntegration::QuadraticReduced},
    ShellWords{ShellBehavior::Membrane, ShellIntegration::Quadratic}};

inline constexpr std::array<ShellWords, 2> SHELL_PROP_NONLINEAR_C3_HEAT{
    ShellWords{ShellBehavior::ThickShell, ShellIntegration::Linear},
    ShellWords{ShellBehavior::Membrane, ShellIntegration::Linear}};
inline constexpr std::array<ShellWords, 2> SHELL_PROP_NONLINEAR_C4_HEAT{
    ShellWords{ShellBehavior::ThickShell, ShellIntegration::Linear},
    ShellWords{ShellBehavior::Membrane, ShellIntegration::Linear}};
inline constexpr std::array<ShellWords, 1> SHELL_PROP_NONLINEAR_C6_HEAT{
    ShellWords{ShellBehavior::Membrane, ShellIntegration::Quadratic}};
inline constexpr std::array<ShellWords, 2> SHELL_PROP_NONLINEAR_C8_HEAT{
    ShellWords{ShellBehavior::ThickShell, ShellIntegration::Quadratic},
    ShellWords{ShellBehavior::Membrane, ShellIntegration::Quadratic}};

// The keyword lines of the card, in the order of `ShellPropNonlinearCard::lines`.
inline constexpr std::size_t SHELL_PROP_NONLINEAR_C3 = 0;
inline constexpr std::size_t SHELL_PROP_NONLINEAR_C4 = 1;
inline constexpr std::size_t SHELL_PROP_NONLINEAR_C6 = 2;
inline constexpr std::size_t SHELL_PROP_NONLINEAR_C8 = 3;

inline constexpr std::array<ShellLineRules, 4> SHELL_PROP_NONLINEAR_LINES{
    ShellLineRules{.keyword = "ThreeNodeElems",
                   .behaviorName = "behavior3",
                   .integrationName = "integration3",
                   .heatBehaviorName = "heatBehavior3",
                   .heatIntegrationName = "heatIntegration3",
                   .structural = SHELL_PROP_NONLINEAR_C3_STRUCTURAL,
                   .heat = SHELL_PROP_NONLINEAR_C3_HEAT},
    ShellLineRules{.keyword = "FourNodeElems",
                   .behaviorName = "behavior4",
                   .integrationName = "integration4",
                   .heatBehaviorName = "heatBehavior4",
                   .heatIntegrationName = "heatIntegration4",
                   .structural = SHELL_PROP_NONLINEAR_C4_STRUCTURAL,
                   .heat = SHELL_PROP_NONLINEAR_C4_HEAT},
    ShellLineRules{.keyword = "SixNodeElems",
                   .behaviorName = "behavior6",
                   .integrationName = "integration6",
                   .heatBehaviorName = "heatBehavior6",
                   .heatIntegrationName = "heatIntegration6",
                   .structural = SHELL_PROP_NONLINEAR_C6_STRUCTURAL,
                   .heat = SHELL_PROP_NONLINEAR_C6_HEAT},
    ShellLineRules{.keyword = "EightNodeElems",
                   .behaviorName = "behavior8",
                   .integrationName = "integration8",
                   .heatBehaviorName = "heatBehavior8",
                   .heatIntegrationName = "heatIntegration8",
                   .structural = SHELL_PROP_NONLINEAR_C8_STRUCTURAL,
                   .heat = SHELL_PROP_NONLINEAR_C8_HEAT}};

// One ShellPropNonlinear card (SOL 400): the nonlinear extension of the ShellProp, CompProp or CompPropGlobal with the
// same id, for the shell elements (ShellQuad4, ShellQuad4Drilling, ShellQuad8, ShellTria3, ShellTria3Drilling,
// ShellTria6) that name it. It also gives the implicit heat transfer shell elements their formulation (analysisType =
// ImplicitHeat or ImplicitStructuralHeat): the structural and the heat use are one card. It is honoured in SOL 400
// only.
//
// Record: ShellPropNonlinear;id;matId1;matId2;analysisType;<keyed sections>
//   ThreeNodeElems;behavior3;integration3;heatBehavior3;heatIntegration3
//   FourNodeElems;behavior4;integration4;heatBehavior4;heatIntegration4
//   SixNodeElems;behavior6;integration6;heatBehavior6;heatIntegration6
//   EightNodeElems;behavior8;integration8;heatBehavior8;heatIntegration8
//
// The ID is the one of the property it extends, so it is in the space of its own card type (one ShellPropNonlinear for
// each property) and is a reference to a property (a rule between cards says it is a ShellProp, CompProp or
// CompPropGlobal). matId1 and matId2 are the membrane and bending materials: a blank or 0 keeps the ones of the
// ShellProp, a value above 0 replaces them, and both are ignored for a CompProp or CompPropGlobal. They name a
// structural material, or a HeatIsoMat or HeatAnisoMat for the heat analysis (the Material target falls back to those).
// analysisType is ImplicitStructural, ImplicitHeat or ImplicitStructuralHeat, the default.
//
// The keyword lines may come in any order or not at all; a line that is not in the card gets the defaults of its
// keyword, so `lines` always holds the four lines resolved and a line is written only when a word of it is not the
// default. A blank behaviour is the default of the line; a blank integration is the first scheme the table lists for
// the behaviour (see resolveShellLine), so a deck that gives ThinShell alone gets LinearDiscreteKirchhoff and one that
// gives Membrane alone gets Linear or Quadratic.
struct ShellPropNonlinearCard
{
    base::EntityId id = 0;
    base::EntityId matId1 = 0; // 0: the matId1 of the ShellProp
    base::EntityId matId2 = 0; // 0: the matId2 of the ShellProp
    PropertyAnalysis analysisType = PropertyAnalysis::StructuralAndHeat;
    std::array<ShellLine, 4> lines = defaultLines(SHELL_PROP_NONLINEAR_LINES);
};

} // namespace oor::model
