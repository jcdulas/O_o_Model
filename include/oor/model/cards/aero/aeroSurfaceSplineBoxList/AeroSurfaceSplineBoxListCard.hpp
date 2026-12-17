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

// method of an AeroSurfaceSplineBoxList: how the surface is fitted through the structural grid points.
enum class AeroSurfaceSplineBoxListMethod : std::uint8_t
{
    InfinitePlate,      // InfinitePlateSpline: the Harder-Desmarais infinite plate spline (the default)
    ThinPlate,          // ThinPlateSpline
    FinitePlate,        // FiniteSurfaceSpline: the method that uses elemCountX and elemCountY
    RadialInterpolation // RigidSurfaceSpline: the method that uses functionKind and coreRadius
};

inline constexpr std::array<std::string_view, 4> AERO_SURFACE_SPLINE_BOX_LIST_METHOD_WORDS{
    "InfinitePlateSpline", "ThinPlateSpline", "FiniteSurfaceSpline", "RigidSurfaceSpline"};

// One AeroSurfaceSplineBoxList card: a surface spline like AeroSurfaceSpline, for any aerodynamic geometry: the points
// it moves are listed in an AeroBoxList instead of being a run of box numbers.
//
// Record: AeroSurfaceSplineBoxList;id;aeroPanelId;aeroBoxListId;nodeSetId;linearFlexibility;method;usage;elemCountX;
//     elemCountY;functionKind;coreRadius
// Field 4 (the blank cell after aeroBoxListId) is not used. The format calls the first field id in the description and
// id in the layout; the layout name is used. aeroPanelId is the aerodynamic component that gives the interpolation
// surface: an aerodynamic panel or body panel, or the component number (componentId) of the AeroQuad4 and AeroTria3 of
// an aerodynamic mesh (ReferenceTarget::AeroPanelOrComponent). AeroBoxList (ReferenceTarget::AeroList) lists the boxes,
// or the aerodynamic grid points of an AeroNode mesh, or, with the Mach box method, the (x, y) pairs of an
// AeroFactorList. nodeSetId is the IdList or TypedIdList of structural grid points. linearFlexibility is the linear
// attachment flexibility (zero or more, 0.0 by default) and usage is PointForceLoad, Displacement or Both (the
// default).
//
// The method decides which of the four last fields count: elemCountX and elemCountY (positive, 10 by default) are the
// finite elements along the local x and y axes of the finite plate spline; functionKind (WendlandFunction2 by default)
// and coreRadius are the Wendland function and its radius of support for the radial interpolation spline. The
// continuation line is optional. The card keeps elemCountX, elemCountY and functionKind whatever the method is (a value
// a method ignores harms nothing), and coreRadius too, but a radial interpolation spline needs coreRadius: it has no
// default and nothing could stand for the missing radius. A blank coreRadius is std::nullopt.
struct AeroSurfaceSplineBoxListCard
{
    static constexpr std::int32_t DEFAULT_ELEMENTS = 10;

    base::EntityId id = 0;
    base::EntityId aeroPanelId = 0;
    base::EntityId aeroBoxListId = 0;
    base::EntityId nodeSetId = 0;
    double linearFlexibility = 0.0;
    AeroSurfaceSplineBoxListMethod method = AeroSurfaceSplineBoxListMethod::InfinitePlate;
    SplineUsage usage = SplineUsage::Both;
    std::int32_t elemCountX = DEFAULT_ELEMENTS;
    std::int32_t elemCountY = DEFAULT_ELEMENTS;
    SplineRadialFunction functionKind = SplineRadialFunction::Wendland2;
    std::optional<double> coreRadius;
};

} // namespace oor::model
