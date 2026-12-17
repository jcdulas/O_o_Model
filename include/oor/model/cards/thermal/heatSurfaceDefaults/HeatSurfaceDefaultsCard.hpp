#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// The kind field of a HeatSurfaceDefaults: the default type of the surface of a HeatSurfacePointOrLine (GeomPoint,
// Line, EllipticCylinder, ForcedConvectionTube, Tube) or of a HeatSurfaceNodes (ReversedNormal, AreaTria3, AreaQuad4,
// AreaTria6, AreaQuad8). The enumerators are numbered in the order of HEAT_SURFACE_TYPE_WORDS, which is the order the
// format lists them in.
enum class HeatSurfaceDefaultsSurfaceType : std::uint8_t
{
    Point,
    Line,
    Rev,
    Area3,
    Area4,
    Elcyl,
    Ftube,
    Area6,
    Area8,
    Tube
};

inline constexpr std::array<std::string_view, 10> HEAT_SURFACE_TYPE_WORDS{"Point",
                                                                          "Line",
                                                                          "ReversedNormal",
                                                                          "AreaTria3",
                                                                          "AreaQuad4",
                                                                          "EllipticCylinder",
                                                                          "ForcedConvectionTube",
                                                                          "AreaTria6",
                                                                          "AreaQuad8",
                                                                          "Tube"};

// One HeatSurfaceDefaults card: the default values of the HeatSurfacePointOrLine, HeatSurfaceNodes and HeatSurfaceSide
// surface elements. A deck may have one.
//
// Record: HeatSurfaceDefaults;kind;frontViewId;backViewId;frontRadiationPropId;backRadiationPropId;propId;
//     orientationNode;directionFrameId;direction1;direction2;direction3
// Every field may be blank. kind has no default of its own (blank: nothing, `std::nullopt`) and direction1, direction2
// and direction3 stay absent when blank. The IDs are 0 when blank (a ViewFactorFace, RadiationProp, HeatSurfaceProp,
// grid point or system that no default names): frontViewId and backViewId name ViewFactorFace cards,
// frontRadiationPropId and backRadiationPropId RadiationProp cards, propId a HeatSurfaceProp, orientationNode a grid
// point (0 by default), directionFrameId a coordinate system. A directionFrameId of 0 is the basic system, the same as
// a blank. The orientation vector direction1, direction2, direction3 is given in system directionFrameId and is not
// used when orientationNode is given; the format says orientationNode is only a default when it is positive, which is
// the business of the card that takes the default. This card only holds the values; the HeatSurfaceSide,
// HeatSurfaceNodes and HeatSurfacePointOrLine give a blank ViewFactorFace, RadiationProp, orientationNode,
// directionFrameId and orientation vector (0 and absent: no card has the ID 0) the default of the HeatSurfaceDefaults
// when a deck is read (their `finishRead`, and Model::applyDefaults for a HeatSurfaceDefaults added later), and a
// HeatSurfaceNodes with a blank kind takes the kind of the HeatSurfaceDefaults when it is a type of a HeatSurfaceNodes
// (ReversedNormal, AreaTria3, AreaQuad4, AreaTria6, AreaQuad8). The kind and the propId of a HeatSurfacePointOrLine
// stay required on that card.
struct HeatSurfaceDefaultsCard
{
    std::optional<HeatSurfaceDefaultsSurfaceType> kind;
    base::EntityId frontViewId = 0;
    base::EntityId backViewId = 0;
    base::EntityId frontRadiationPropId = 0;
    base::EntityId backRadiationPropId = 0;
    base::EntityId propId = 0;
    base::EntityId orientationNode = 0;
    base::EntityId directionFrameId = 0;
    std::optional<double> direction1;
    std::optional<double> direction2;
    std::optional<double> direction3;

    [[nodiscard]] bool operator==(const HeatSurfaceDefaultsCard&) const noexcept = default;
};

} // namespace oor::model
