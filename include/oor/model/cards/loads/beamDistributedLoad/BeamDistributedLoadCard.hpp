#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <optional>

namespace oor::model
{

// kind: the direction of a BeamDistributedLoad load. F is a force and M a moment; xCoord, Y, Z is the axis in the basic
// coordinate system, and an E at the end puts the axis in the element coordinate system.
enum class BarLoadType : std::uint8_t
{
    FX,
    FY,
    FZ,
    FXE,
    FYE,
    FZE,
    MX,
    MY,
    MZ,
    MXE,
    MYE,
    MZE
};

// scaleFactor: how xCoord1 and xCoord2 are measured along the element axis: ActualLength actual lengths,
// FractionalLength fractions of the length; PR (projected) measures the length of a distributed load projected on the
// axis it acts along.
enum class BarLoadScale : std::uint8_t
{
    LE,
    FR,
    LEPR,
    FRPR
};

// One BeamDistributedLoad card: a concentrated or distributed load on a Bar2, Beam2 or CurvedBeam2 element.
//
// Record: BeamDistributedLoad;id;elemId;kind;scaleFactor;xCoord1;pressure1;xCoord2;pressure2
// A blank xCoord2 is xCoord1 (blank xCoord2 or xCoord2 = xCoord1 is a concentrated load pressure1 at xCoord1): xCoord2
// is stored resolved and always written. A blank pressure2 stays blank on the card (written back blank) and is taken as
// pressure1, also when xCoord2 is given: a uniform load pressure1 from xCoord1 to xCoord2. A load that falls linearly
// from pressure1 to nothing is written with pressure2 = 0. effectiveP2() is the value the loads are made with.
struct BeamDistributedLoadCard
{
    base::EntityId id = 0;
    base::EntityId elemId = 0;
    BarLoadType kind = BarLoadType::FX;
    BarLoadScale scaleFactor = BarLoadScale::LE;
    double xCoord1 = 0.0;
    double pressure1 = 0.0;
    double xCoord2 = 0.0;
    std::optional<double> pressure2; // none: the field is blank

    [[nodiscard]] bool isConcentrated() const noexcept { return xCoord2 == xCoord1; }
    // The pressure2 the loads are made with: the value given, else pressure1 (a uniform load; at a concentrated load
    // pressure2 plays no part).
    [[nodiscard]] double effectiveP2() const noexcept { return pressure2.value_or(pressure1); }
    [[nodiscard]] bool isFractional() const noexcept
    {
        return scaleFactor == BarLoadScale::FR || scaleFactor == BarLoadScale::FRPR;
    }
};

} // namespace oor::model
