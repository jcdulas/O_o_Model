#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/PropertyExtensionWords.hpp"

#include <array>

namespace oor::model
{

// The words the TwoNodeElems line of a BeamPropNonlinear allows: the one behaviour of a beam and the four integration
// schemes (closed and open thin-walled sections have their own), the first of which, linear/cubic, is the default.
inline constexpr std::array<ElementBehavior, 1> BEAM_PROP_NONLINEAR_BEHAVIORS{ElementBehavior::Beam};
inline constexpr std::array<IntegrationScheme, 4> BEAM_PROP_NONLINEAR_INTEGRATIONS{
    IntegrationScheme::LinearCubic, IntegrationScheme::LinearCubicClosed, IntegrationScheme::LinearCubicOpen,
    IntegrationScheme::LinearShear};

// The keyword lines of the card, in the order of `BeamPropNonlinearCard::groups`: only TwoNodeElems (an element with
// two end grids).
inline constexpr std::array<BehaviorRules, 1> BEAM_PROP_NONLINEAR_GROUPS{
    BehaviorRules{.keyword = "TwoNodeElems",
                  .behaviorName = "behavior2",
                  .integrationName = "integration2",
                  .behaviors = BEAM_PROP_NONLINEAR_BEHAVIORS,
                  .integrations = BEAM_PROP_NONLINEAR_INTEGRATIONS}};

// One BeamPropNonlinear card (SOL 400): the nonlinear extension of the BeamProp or BeamShapeProp with the same id.
// Elements that name the BeamProp or BeamShapeProp get the properties of this card too; the BeamPropNonlinear is
// honoured in SOL 400 only, and the taper of the Beam2 is ignored (only the section at end A is used).
//
// Record: BeamPropNonlinear;id;matId;sectionIntegration;<keyed sections>
//   TwoNodeElems;behavior2;integration2
//
// The ID is the one of the BeamProp or BeamShapeProp it extends, so it is in the space of its own card type (one
// BeamPropNonlinear for each BeamProp or BeamShapeProp) and is a reference to a property. A blank matId, or 0, keeps
// the material of the BeamProp or BeamShapeProp; a matId above 0 replaces it.
//
// The TwoNodeElems line may be missing: its words then take their defaults, so `groups` always holds them resolved and
// the line is written only when a word is not the default.
struct BeamPropNonlinearCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0; // 0: the material of the BeamProp or BeamShapeProp
    SectionIntegration sectionIntegration = SectionIntegration::Smeared;
    std::array<BehaviorGroup, 1> groups = defaultGroups(BEAM_PROP_NONLINEAR_GROUPS);
};

} // namespace oor::model
