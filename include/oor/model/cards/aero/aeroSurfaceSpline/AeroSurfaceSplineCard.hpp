#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/aero/AeroSupport.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// method of an AeroSurfaceSpline: how the surface is fitted through the structural grid points.
enum class AeroSurfaceSplineMethod : std::uint8_t
{
    InfinitePlate, // InfinitePlateSpline: the Harder-Desmarais infinite plate spline (the default)
    ThinPlate,     // ThinPlateSpline
    FinitePlate    // FiniteSurfaceSpline: the only method that looks at elemCountX and elemCountY
};

inline constexpr std::array<std::string_view, 3> AERO_SURFACE_SPLINE_METHOD_WORDS{
    "InfinitePlateSpline", "ThinPlateSpline", "FiniteSurfaceSpline"};

// One AeroSurfaceSpline card: a surface spline that carries the displacements of a set of structural grid points to a
// regular array of aerodynamic boxes, and the aerodynamic forces back to the grid points.
//
// Record: AeroSurfaceSpline;id;aeroPanelId;firstBox;lastBox;nodeSetId;linearFlexibility;method;usage;elemCountX;
//     elemCountY
// aeroPanelId is the aerodynamic element (an AeroLiftingPanel, AeroBody, AeroMachBoxPanel, AeroStripPanel,
// AeroPistonPanel, ReferenceTarget::AeroElement) whose plane the spline lies in. The boxes firstBox to lastBox are the
// ones it moves, numbered as the aerodynamic panel or body numbers them (ReferenceTarget::AeroBox: a number that no
// aerodynamic panel or body owns is not an error here, because with the Mach box method the numbers count the (x, y)
// pairs of an AeroFactorList instead). The field table of the format says lastBox >= firstBox (the text of its
// description loses the sign), so one box is a legal spline. nodeSetId is the IdList or TypedIdList that lists the
// structural grid points.
//
// linearFlexibility is the linear attachment flexibility, a length squared: zero makes the surface pass through every
// deflected grid point, a value far above the area of the spline gives a least-squares plane, and in between the
// surface is smoothed. usage keeps the spline out of the force transformation (Displacement) or out of the displacement
// transformation (PointForceLoad); a blank is Both. elemCountX and elemCountY are the numbers of finite elements along
// the local x and y axes of the spline, which only FiniteSurfaceSpline uses; the continuation line holding them is
// optional. They are kept whatever method is (a value the method ignores harms nothing, and refusing it would turn a
// deck that the solver reads into text), and each is always positive.
struct AeroSurfaceSplineCard
{
    static constexpr std::int32_t DEFAULT_ELEMENTS = 10;

    base::EntityId id = 0;
    base::EntityId aeroPanelId = 0;
    base::EntityId firstBox = 0;
    base::EntityId lastBox = 0;
    base::EntityId nodeSetId = 0;
    double linearFlexibility = 0.0;
    AeroSurfaceSplineMethod method = AeroSurfaceSplineMethod::InfinitePlate;
    SplineUsage usage = SplineUsage::Both;
    std::int32_t elemCountX = DEFAULT_ELEMENTS;
    std::int32_t elemCountY = DEFAULT_ELEMENTS;
};

} // namespace oor::model
