#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/PropertyExtensionWords.hpp"

#include <array>
#include <optional>
#include <vector>

namespace oor::model
{

// The words the keyword lines of a PlaneCompProp allow: a plane composite is plane strain (PlaneStrainComposite, the
// default) or axisymmetric (AxisymComposite), for the structure and for the heat; the integration code goes with the
// number of grids (Linear for the 4-node quadrilateral, Quadratic for the 8-node one). The first word of each list is
// the one the format
//  underlines, the default of a line that is not in the card.
inline constexpr std::array<ElementBehavior, 2> PLANE_COMP_PROP_BEHAVIORS{ElementBehavior::PlaneStrainComposite,
                                                                          ElementBehavior::AxisymmetricComposite};
inline constexpr std::array<IntegrationScheme, 1> PLANE_COMP_PROP_LINEAR{IntegrationScheme::Linear};
inline constexpr std::array<IntegrationScheme, 1> PLANE_COMP_PROP_QUADRATIC{IntegrationScheme::Quadratic};

// The keyword lines of the card, in the order of `PlaneCompPropCard::groups`: FourNodeElems (four corner grids) and
// EightNodeElems (four corner grids and four midside grids).
inline constexpr std::size_t PLANE_COMP_PROP_C4 = 0;
inline constexpr std::size_t PLANE_COMP_PROP_C8 = 1;

inline constexpr std::array<BehaviorRules, 2> PLANE_COMP_PROP_GROUPS{
    BehaviorRules{.keyword = "FourNodeElems",
                  .behaviorName = "behavior4",
                  .integrationName = "integration4",
                  .heatBehaviorName = "heatBehavior4",
                  .heatIntegrationName = "heatIntegration4",
                  .behaviors = PLANE_COMP_PROP_BEHAVIORS,
                  .integrations = PLANE_COMP_PROP_LINEAR,
                  .heatBehaviors = PLANE_COMP_PROP_BEHAVIORS,
                  .heatIntegrations = PLANE_COMP_PROP_LINEAR},
    BehaviorRules{.keyword = "EightNodeElems",
                  .behaviorName = "behavior8",
                  .integrationName = "integration8",
                  .heatBehaviorName = "heatBehavior8",
                  .heatIntegrationName = "heatIntegration8",
                  .behaviors = PLANE_COMP_PROP_BEHAVIORS,
                  .integrations = PLANE_COMP_PROP_QUADRATIC,
                  .heatBehaviors = PLANE_COMP_PROP_BEHAVIORS,
                  .heatIntegrations = PLANE_COMP_PROP_QUADRATIC}};

// One ply of a PlaneCompProp: the global ply ID, the material, the thickness (a fraction of the element thickness when
// direction is positive, the actual thickness when it is negative) and the orientation angle.
struct PlaneCompPropPly
{
    base::EntityId globalId = 0; // globalPlyId<i>, unique in the card
    base::EntityId matId = 0;
    double thickness = 0.0;
    double thetaInDegrees = 0.0;

    [[nodiscard]] bool operator==(const PlaneCompPropPly&) const noexcept = default;
};

// One PlaneCompProp card (SOL 400): the property of a plane strain or axisymmetric composite, which a PlaneStrainQuad9,
// ShellQuad4, ShellQuad8 or AxisymQuad9 names. Its plies have global ply IDs, shared with the CompPropGlobal and
// CompSolidPropNonlinear plies.
//
// Record: PlaneCompProp;id;direction;thicknessOption;bondAllowable;analysisType;<keyed sections>
//   FourNodeElems;behavior4;integration4;heatBehavior4;heatIntegration4
//   EightNodeElems;behavior8;integration8;heatBehavior8;heatIntegration8
//   (blank key);globalPlyId;plyMatId;thickness;materialAngle
//
// direction is 1 or 2 (default 1) for the direction of the layers, negative when the thicknesses are actual lengths and
// not fractions. thicknessOption is the out-of-plane thickness (default 1.0). bondAllowable, the allowable interlaminar
// shear stress of the bond, has no default: a blank one is `std::nullopt`. analysisType is ImplicitStructural,
// ImplicitHeat or ImplicitStructuralHeat, the default.
//
// A keyword line that is not in the card gets the defaults of its keyword, so `groups` always holds both lines resolved
// and a line is written only when a word of it is not the default. A card has at least one ply, with distinct IDs. The
// format asks that fractions add up to 1.0 and that a PlaneCompProp has an ID no other property has: rules
// between values and between cards, left to the checks of the model. This is a primary property: the card has the ID of
// the property space.
struct PlaneCompPropCard
{
    base::EntityId id = 0;
    int direction = 1;
    double thicknessOption = 1.0;
    std::optional<double> bondAllowable;
    PropertyAnalysis analysisType = PropertyAnalysis::StructuralAndHeat;
    std::array<BehaviorGroup, 2> groups = defaultGroups(PLANE_COMP_PROP_GROUPS);
    std::vector<PlaneCompPropPly> plies;

    [[nodiscard]] double totalThickness() const noexcept
    {
        double sum = 0.0;
        for (const PlaneCompPropPly& ply : plies)
            sum += ply.thickness;
        return sum;
    }
};

} // namespace oor::model
