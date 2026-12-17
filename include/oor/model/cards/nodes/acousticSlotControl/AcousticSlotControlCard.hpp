#pragma once

#include <cstdint>
#include <optional>

namespace oor::model
{

// One AcousticSlotControl card: the harmonic index and the default values of the acoustic cavity (slot) analysis, which
// the AcousticSlotSurfacePoint, AcousticSlotBoundary, AcousticAxisymFluid2 to AcousticAxisymFluid4 and AcousticSlot3 or
// AcousticSlot4 cards leave blank (the format asks for a value here, in the defaultDensity, defaultBulkModulus and
// defaultSlotCount fields, when one of them does). Only one AcousticSlotControl card is allowed in a deck; the table
// reports a second one when the deck is read.
//
// Record: AcousticSlotControl;defaultDensity;defaultBulkModulus;harmonic;defaultSlotWidth;defaultSlotCount
//
// defaultDensity is the default fluid density (above zero), defaultBulkModulus the default bulk modulus (zero or more:
// 0.0 is an incompressible fluid), harmonic the harmonic index (zero or more), defaultSlotWidth the default slot width
// and defaultSlotCount the default number of slots (zero or more: no matrices are made for zero slots). Every field may
// be blank and the format gives no default, so a blank one is kept blank (an empty optional, a NaN or -1 in the
// column). The format prints the sign of defaultSlotWidth badly (a greater-than with its bar apart): it is read as zero
// or more, like its other width, the slotWidth of the AcousticSlotSurfacePoint card, has.
struct AcousticSlotControlCard
{
    std::optional<double> defaultDensity;
    std::optional<double> defaultBulkModulus;
    std::optional<std::int32_t> harmonic;
    std::optional<double> defaultSlotWidth;
    std::optional<std::int32_t> defaultSlotCount;
};

} // namespace oor::model
