#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/PropertyExtensionWords.hpp"

#include <array>

namespace oor::model
{

// The words the TwoNodeElems line of a BarPropNonlinear allows: the one behaviour of a bar and the three integration
// schemes, the first of which, linear/cubic, is the default.
inline constexpr std::array<ElementBehavior, 1> BAR_PROP_NONLINEAR_BEHAVIORS{ElementBehavior::Bar};
inline constexpr std::array<IntegrationScheme, 3> BAR_PROP_NONLINEAR_INTEGRATIONS{
    IntegrationScheme::LinearCubic, IntegrationScheme::LinearCubicClosed, IntegrationScheme::LinearShear};

// The keyword lines of the card, in the order of `BarPropNonlinearCard::groups`: only TwoNodeElems (an element with two
// end grids).
inline constexpr std::array<BehaviorRules, 1> BAR_PROP_NONLINEAR_GROUPS{
    BehaviorRules{.keyword = "TwoNodeElems",
                  .behaviorName = "behavior2",
                  .integrationName = "integration2",
                  .behaviors = BAR_PROP_NONLINEAR_BEHAVIORS,
                  .integrations = BAR_PROP_NONLINEAR_INTEGRATIONS}};

// One BarPropNonlinear card (SOL 400): the nonlinear extension of the BarProp or BarShapeProp with the same id.
// Elements that name the BarProp or BarShapeProp get the properties of this card too; the BarPropNonlinear is honoured
// in SOL 400 only.
//
// Record: BarPropNonlinear;id;matId;sectionIntegration;<keyed sections>
//   TwoNodeElems;behavior2;integration2
//
// The ID is the one of the BarProp or BarShapeProp it extends, so it is in the space of its own card type (one
// BarPropNonlinear for each BarProp or BarShapeProp) and is a reference to a property. A blank matId, or 0, keeps the
// material of the BarProp or BarShapeProp; a matId above 0 replaces it (it may name an IsoMat and the nonlinear laws
// that go with it by the same ID).
//
// The TwoNodeElems line may be missing: its words then take their defaults, so `groups` always holds them resolved and
// the line is written only when a word is not the default.
struct BarPropNonlinearCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0; // 0: the material of the BarProp or BarShapeProp
    SectionIntegration sectionIntegration = SectionIntegration::Smeared;
    std::array<BehaviorGroup, 1> groups = defaultGroups(BAR_PROP_NONLINEAR_GROUPS);
};

} // namespace oor::model
