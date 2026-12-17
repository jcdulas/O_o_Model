#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/aero/AeroSupport.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// method of an AeroFiniteSurfaceSpline: the degrees of freedom of the independent points that connect to the virtual
// surface.
enum class AeroFiniteSurfaceSplineMethod : std::uint8_t
{
    Translations,            // FiniteSurfaceSpline3: the three translations only
    TranslationsAndRotations // FiniteSurfaceSpline6: all six degrees of freedom (the default)
};

inline constexpr std::array<std::string_view, 2> AERO_FINITE_SURFACE_SPLINE_METHOD_WORDS{"FiniteSurfaceSpline3",
                                                                                         "FiniteSurfaceSpline6"};

// surfaceKind of an AeroFiniteSurfaceSpline: what the elements of the virtual surface (the aeroBoxListId
// surfaceElemListId) are.
enum class AeroFiniteSurfaceSplineSurfaceType : std::uint8_t
{
    Aero, // AeroUnsteadyParams: boxes or elements of the aerodynamic mesh (the default)
    Struc // Structure: shell elements of the structure
};

inline constexpr std::array<std::string_view, 2> AERO_FINITE_SURFACE_SPLINE_SURFACE_TYPE_WORDS{"AeroMesh", "Structure"};

// surfaceMethod of an AeroFiniteSurfaceSpline: the degrees of freedom of the virtual surface that connect to the
// dependent points.
enum class AeroFiniteSurfaceSplineSurfaceMethod : std::uint8_t
{
    TranslationsAndRotations, // VibrationSimple6: all six degrees of freedom (the default)
    Translations              // VibrationSimple3: the three translations only
};

inline constexpr std::array<std::string_view, 2> AERO_FINITE_SURFACE_SPLINE_SURFACE_METHOD_WORDS{"VibrationSimple6",
                                                                                                 "VibrationSimple3"};

// connectionMethod of an AeroFiniteSurfaceSpline: how the points of the two meshes are tied to the virtual surface.
enum class AeroFiniteSurfaceSplineConnection : std::uint8_t
{
    NodalProximity, // NodeProximity: the nearest points of the other mesh (the default)
    CircularBias    // CircularBias: points that surround the one to connect, found through the elements of the surface
};

inline constexpr std::array<std::string_view, 2> AERO_FINITE_SURFACE_SPLINE_CONNECTION_WORDS{"NodeProximity",
                                                                                             "CircularBias"};

// One AeroFiniteSurfaceSpline card: a finite surface spline between two meshes in 6 or 3 degrees of freedom. A virtual
// surface mesh sits between them, and virtual RigidInterpolation elements that the solver generates tie each mesh to
// it.
//
// Record: AeroFiniteSurfaceSpline;id;aeroPanelId;aeroBoxListId;nodeSetId;linearFlexibility;method;usage;surfaceKind;
//     surfaceElemListId;independentPointCount;dependentPointCount;surfaceMethod;rotationFlexibility;connectionMethod;
//     nodeCount;projectionTolerance;cycleCount;augmentationWeight
// Field 4 (the blank cell after aeroBoxListId) is not used and must be blank; the card has 19 fields. aeroPanelId is
//  the aerodynamic panel (ReferenceTarget::AeroElement); it may be blank when an AeroNode mesh gives the aerodynamic
//  points, and it is needed only to name one of the AeroStripPanel or AeroPistonPanel the points come from (an AeroBody
//  body is not supported). AeroBoxList (ReferenceTarget::AeroList) lists the boxes or the aerodynamic grid points to
//  interpolate; nodeSetId is the IdList or TypedIdList of structural grid points. surfaceElemListId is the AeroBoxList
//  (ReferenceTarget::AeroList) of the shell elements of the virtual surface (the boxes of an aerodynamic panel or body
//  when surfaceKind is AeroUnsteadyParams, structural ShellQuad4, ShellQuad4Drilling, ShellTria3 or ShellTria3Drilling
//  elements when it is Structure). It may be blank only when aeroPanelId is given and surfaceKind is AeroMesh; with an
//  AeroNode mesh (no aerodynamic panel or body) or a structural surface it must name the AeroBoxList that defines the
//  surface.
//
// linearFlexibility and rotationFlexibility are the linear and rotational attachment flexibilities (zero or more, 0.0
// each; zero is rigid). independentPointCount and dependentPointCount are the least number of structural (independent)
// and aerodynamic (dependent) points tied to each virtual point, 3 each. The four last fields (nodeCount,
// projectionTolerance, cycleCount, augmentationWeight) tune the circular bias connection and serve only when
// connectionMethod is CircularBias: nodeCount positive (1), projectionTolerance the tolerance of the projection as a
// percentage of the element size (any real, 100.0), cycleCount positive (3), augmentationWeight zero or more (0.0).
// They are kept whatever connectionMethod is, because a value the nodal proximity method does not use harms nothing,
// and refusing it would turn a deck that the solver may read into text.
struct AeroFiniteSurfaceSplineCard
{
    base::EntityId id = 0;
    base::EntityId aeroPanelId = 0; // 0 is blank
    base::EntityId aeroBoxListId = 0;
    base::EntityId nodeSetId = 0;
    double linearFlexibility = 0.0;
    AeroFiniteSurfaceSplineMethod method = AeroFiniteSurfaceSplineMethod::TranslationsAndRotations;
    SplineUsage usage = SplineUsage::Both;
    AeroFiniteSurfaceSplineSurfaceType surfaceKind = AeroFiniteSurfaceSplineSurfaceType::Aero;
    base::EntityId surfaceElemListId = 0; // 0 is blank
    std::int32_t independentPointCount = 3;
    std::int32_t dependentPointCount = 3;
    AeroFiniteSurfaceSplineSurfaceMethod surfaceMethod = AeroFiniteSurfaceSplineSurfaceMethod::TranslationsAndRotations;
    double rotationFlexibility = 0.0;
    AeroFiniteSurfaceSplineConnection connectionMethod = AeroFiniteSurfaceSplineConnection::NodalProximity;
    std::int32_t nodeCount = 1;
    double projectionTolerance = 100.0;
    std::int32_t cycleCount = 3;
    double augmentationWeight = 0.0;
};

} // namespace oor::model
