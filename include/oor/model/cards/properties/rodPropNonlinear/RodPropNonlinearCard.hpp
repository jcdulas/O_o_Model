#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/PropertyExtensionWords.hpp"

#include <array>

namespace oor::model
{

// The words the TwoNodeElems line of a RodPropNonlinear allows: a rod has one behaviour and one integration scheme,
// for the structure and for the heat.
inline constexpr std::array<ElementBehavior, 1> ROD_PROP_NONLINEAR_BEHAVIORS{ElementBehavior::Rod};
inline constexpr std::array<IntegrationScheme, 1> ROD_PROP_NONLINEAR_INTEGRATIONS{IntegrationScheme::Linear};

// The keyword lines of the card, in the order of `RodPropNonlinearCard::groups`: only TwoNodeElems (an element with two
// end grids).
inline constexpr std::array<BehaviorRules, 1> ROD_PROP_NONLINEAR_GROUPS{
    BehaviorRules{.keyword = "TwoNodeElems",
                  .behaviorName = "behavior2",
                  .integrationName = "integration2",
                  .heatBehaviorName = "heatBehavior2",
                  .heatIntegrationName = "heatIntegration2",
                  .behaviors = ROD_PROP_NONLINEAR_BEHAVIORS,
                  .integrations = ROD_PROP_NONLINEAR_INTEGRATIONS,
                  .heatBehaviors = ROD_PROP_NONLINEAR_BEHAVIORS,
                  .heatIntegrations = ROD_PROP_NONLINEAR_INTEGRATIONS}};

// One RodPropNonlinear card (SOL 400): the nonlinear extension of the RodProp with the same id. Elements that name the
// RodProp get the properties of this card too; the RodPropNonlinear is honoured in SOL 400 only, and the
// torsionConstant, torsionStressCoefficient and NonStructMass of the RodProp are ignored.
//
// Record: RodPropNonlinear;id;matId;analysisType;<keyed sections>
//   TwoNodeElems;behavior2;integration2;heatBehavior2;heatIntegration2
//
// The ID is the one of the RodProp it extends, so it is in the space of its own card type (one RodPropNonlinear for
// each RodProp) and is a reference to a property. A blank matId, or 0, keeps the material of the RodProp; a matId above
// 0 replaces it (it may name an IsoMat or, for the heat analysis, a HeatIsoMat or HeatAnisoMat). analysisType says
// which elements the card is for: ImplicitStructural (structural), ImplicitHeat (heat) or ImplicitStructuralHeat, the
// default.
//
// The TwoNodeElems line may be missing: its words then take their defaults, so `groups` always holds them resolved and
// the line is written only when a word is not the default.
struct RodPropNonlinearCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0; // 0: the material of the RodProp
    PropertyAnalysis analysisType = PropertyAnalysis::StructuralAndHeat;
    std::array<BehaviorGroup, 1> groups = defaultGroups(ROD_PROP_NONLINEAR_GROUPS);
};

} // namespace oor::model
