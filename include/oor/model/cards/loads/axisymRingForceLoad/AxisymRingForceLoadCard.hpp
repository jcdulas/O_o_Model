#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One AxisymRingForceLoad card: a static concentrated force on a ring of a conical shell model (it needs an
// AxisymConeControl card).
//
// Record: AxisymRingForceLoad;id;ringId;harmonicId;scaleFactor;radialForce;azimuthalForce;axialForce
// harmonicId is a harmonic number, or a sequence of harmonics written "Sn1Tn2" ("S0T10" is the harmonics 0 to 10). The
// force is scaleFactor times the components (radialForce, azimuthalForce, axialForce) in the radial, azimuthal and
// axial directions. ringId names an AxisymConeRing card, which is not modelled yet.
struct AxisymRingForceLoadCard
{
    static constexpr std::int32_t SINGLE_HARMONIC = -1; // harmonicEnd of a card that names one harmonic

    base::EntityId id = 0;
    base::EntityId ringId = 0;                  // ringId
    std::int32_t harmonicId = 0;                // harmonicId, or the first harmonicId of "Sn1Tn2"
    std::int32_t harmonicEnd = SINGLE_HARMONIC; // the last harmonic of "Sn1Tn2"
    double scaleFactor = 0.0;
    double radialForce = 0.0;
    double azimuthalForce = 0.0;
    double axialForce = 0.0;

    [[nodiscard]] bool isSequence() const noexcept { return harmonicEnd != SINGLE_HARMONIC; }
};

} // namespace oor::model
