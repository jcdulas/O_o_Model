#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// surfaceOrLine: what the load acts on. Only the ShellQuad4Drilling and ShellTria3Drilling elements use Line (edge
// loads); the others ignore the field.
enum class PressureKind : std::uint8_t
{
    Surface, // Surface (the default)
    Line     // Line
};

// lineLoadDirection: the direction of a line load (surfaceOrLine = Line) when no vector (frameId, directionX,
// directionY, directionZ) is given.
enum class LineLoadDirection : std::uint8_t
{
    Normal,  // Norm (the default)
    X,       // XDirection in the element coordinate system
    Y,       // YDirection
    Z,       // ZDirection
    Tangent, // Tangent
};

// One FacePressureLoad card: a pressure on a face of a shell or solid element, or on a range of shell elements.
//
// Record: FacePressureLoad;id;elemId;pressure1;pressure2;pressure3;pressure4;node1;node3Or4OrElemId2;frameId;
//     directionX;directionY;directionZ;surfaceOrLine;lineLoadDirection
// or, for a range of shell elements:
// FacePressureLoad;id;elemId;pressure1;pressure2;pressure3;pressure4;Through;elemId2;
//     and the rest as above
// The continuation line is optional: with frameId and directionX to directionZ blank the pressure acts normal to the
// face.
//
// pressure2, pressure3 and pressure4 default to pressure1, so they are stored resolved and always written. The
// exception is surfaceOrLine = Line, where a blank pressure has a meaning of its own (the edge has no load): a blank is
// then stored as NaN and written blank.
struct FacePressureLoadCard
{
    base::EntityId id = 0;
    base::EntityId elemId = 0;
    base::EntityId elemId2 = 0; // the last element of a "Through" range, 0 for a single element
    std::array<double, 4> pressures{0.0, 0.0, 0.0, 0.0};
    base::EntityId node1 = 0;    // solid elements only; 0 = blank
    base::EntityId node3Or4 = 0; // node3 (SolidHexa, SolidPenta, SolidPyramid) or node4 (SolidTetra); 0 = blank
    base::EntityId frameId = 0;
    std::array<double, 3> direction{0.0, 0.0, 0.0}; // directionX to directionZ
    PressureKind kind = PressureKind::Surface;
    LineLoadDirection lineDirection = LineLoadDirection::Normal;

    [[nodiscard]] bool isRange() const noexcept { return elemId2 != 0; }
};

} // namespace oor::model
