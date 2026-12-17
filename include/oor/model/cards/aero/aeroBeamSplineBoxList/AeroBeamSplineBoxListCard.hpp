#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/aero/AeroSupport.hpp"
#include "oor/model/cards/aero/SplineRadialFunction.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// method of an AeroBeamSplineBoxList: the beam spline of the classical method, or the radial interpolation spline.
enum class AeroBeamSplineBoxListMethod : std::uint8_t
{
    Beam,               // Beam (the default)
    RadialInterpolation // RigidSurfaceSpline: the method that uses functionKind and coreRadius
};

inline constexpr std::array<std::string_view, 2> AERO_BEAM_SPLINE_BOX_LIST_METHOD_WORDS{"Beam", "RigidSurfaceSpline"};

// One AeroBeamSplineBoxList card: a beam spline like AeroBeamSpline, for any aerodynamic geometry: the points it moves
// are listed in an AeroBoxList instead of being a run of box numbers.
//
// Record: AeroBeamSplineBoxList;id;aeroPanelId;aeroBoxListId;nodeSetId;linearFlexibility;bendingTorsionRatio;frameId;
//     rotationFlexibilityX;rotationFlexibilityY;usage;method;functionKind;coreRadius
// Fields 4, 11 and 14 (the blank cells) are not used. The format calls the first field id in the description and id in
// the layout; the layout name is used. Field 4 must be blank. Fields 11 and 14 are ignored: a deck may carry a value
// there, and a value in a cell the card does not use cannot be a value of the card (it is dropped when the card is
// written back). aeroPanelId is the aerodynamic component (ReferenceTarget::AeroElement) that gives the interpolation
// surface and AeroBoxList (ReferenceTarget::AeroList) lists the boxes, the aerodynamic grid points of an AeroNode mesh
// or, with the Mach box method, the (x, y) pairs of an AeroFactorList. nodeSetId is the IdList or TypedIdList of
// structural grid points; frameId is the rectangular coordinate system whose y axis is the axis of the beam (0, the
// basic system, by default; a body ignores it).
//
// The flexibilities are as in AeroBeamSpline: linearFlexibility zero or more (0.0 by default), bendingTorsionRatio
// positive (1.0 by default), and rotationFlexibilityX and rotationFlexibilityY for the rotations about the x and y axes
// of the spline, where a NEGATIVE value removes the attachment of that rotation, so the sign is kept.
// rotationFlexibilityX and rotationFlexibilityY have no default and are often left blank: a blank is 0.0, a rigid
// attachment. The continuation line is required: rotationFlexibilityX and rotationFlexibilityY are always written.
//
// method is Beam (default) or RigidSurfaceSpline. functionKind (WendlandFunction2 by default) and coreRadius are the
// Wendland function and the radius of support of the radial interpolation spline. The card keeps them whatever the
// method is (a value a method ignores harms nothing), but a radial interpolation spline needs coreRadius, which has no
// default. A blank coreRadius is std::nullopt.
struct AeroBeamSplineBoxListCard
{
    base::EntityId id = 0;
    base::EntityId aeroPanelId = 0;
    base::EntityId aeroBoxListId = 0;
    base::EntityId nodeSetId = 0;
    double linearFlexibility = 0.0;
    double bendingTorsionRatio = 1.0;
    base::EntityId frameId = 0;
    double rotationFlexibilityX = 0.0;
    double rotationFlexibilityY = 0.0;
    SplineUsage usage = SplineUsage::Both;
    AeroBeamSplineBoxListMethod method = AeroBeamSplineBoxListMethod::Beam;
    SplineRadialFunction functionKind = SplineRadialFunction::Wendland2;
    std::optional<double> coreRadius;
};

} // namespace oor::model
