#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/PropertyExtensionWords.hpp"

#include <array>

namespace oor::model
{

// The words the FourNodeElems line of a ShearPanelPropNonlinear allows: a shear panel has the membrane behaviour and
// one integration scheme.
inline constexpr std::array<ElementBehavior, 1> SHEAR_PANEL_PROP_NONLINEAR_BEHAVIORS{ElementBehavior::Shear};
inline constexpr std::array<IntegrationScheme, 1> SHEAR_PANEL_PROP_NONLINEAR_INTEGRATIONS{IntegrationScheme::Linear};

// The keyword lines of the card, in the order of `ShearPanelPropNonlinearCard::groups`: only FourNodeElems (an element
// with four corner grids).
inline constexpr std::array<BehaviorRules, 1> SHEAR_PANEL_PROP_NONLINEAR_GROUPS{
    BehaviorRules{.keyword = "FourNodeElems",
                  .behaviorName = "behavior4",
                  .integrationName = "integration4",
                  .behaviors = SHEAR_PANEL_PROP_NONLINEAR_BEHAVIORS,
                  .integrations = SHEAR_PANEL_PROP_NONLINEAR_INTEGRATIONS}};

// One ShearPanelPropNonlinear card (SOL 400): the nonlinear extension of the ShearPanelProp with the same id. Elements
// that name the ShearPanelProp get the properties of this card too; the ShearPanelPropNonlinear is honoured in SOL 400
// only, with large membrane rotation and no stringer effectiveness.
//
// Record: ShearPanelPropNonlinear;id;matId;analysisType;<keyed sections>
//   FourNodeElems;behavior4;integration4
//
// The ID is the one of the ShearPanelProp it extends, so it is in the space of its own card type (one
// ShearPanelPropNonlinear for each ShearPanelProp) and is a reference to a property. A blank matId, or 0, keeps the
// material of the ShearPanelProp; a matId above 0 replaces it. analysisType is ImplicitStructural (the default), the
// only analysis a shear panel has: ImplicitHeat and ImplicitStructuralHeat are refused.
//
// The FourNodeElems line may be missing: its words then take their defaults, so `groups` always holds them resolved and
// the line is written only when a word is not the default.
struct ShearPanelPropNonlinearCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0; // 0: the material of the ShearPanelProp
    PropertyAnalysis analysisType = PropertyAnalysis::Structural;
    std::array<BehaviorGroup, 1> groups = defaultGroups(SHEAR_PANEL_PROP_NONLINEAR_GROUPS);
};

} // namespace oor::model
