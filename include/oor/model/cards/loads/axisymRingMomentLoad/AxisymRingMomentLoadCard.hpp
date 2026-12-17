#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One AxisymRingMomentLoad card: a static concentrated moment on a ring of a conical shell model. The card needs an
// AxisymConeControl card in the deck, which is a rule between cards, and a LoadCombination Case Control command that
// selects its set.
//
// Record: AxisymRingMomentLoad;id;ringId;harmonicId;scaleFactor;radialMoment;azimuthalMoment;axialMoment
//
// id is a load set number, shared with the other loads (IdSpace::Group). ringId is the number of the AxisymConeRing the
// moment is on (a node reference). harmonicId is a harmonic number, zero or more, or a sequence of harmonics written
// "Sn1Tn2" ( "S0T10" is the harmonics 0 to 10), which the card keeps as the first harmonic and the last one; a separate
// card is needed for the moment of each harmonic, a sequence being the way to give one moment to many. The moment is
// scaleFactor times the components (radialMoment, azimuthalMoment, axialMoment) in the radial, azimuthal and axial
// directions. scaleFactor is required (a real the format gives no default for); a blank component is 0.0, as for the
// AxisymRingForceLoad card the format of which has the same
struct AxisymRingMomentLoadCard
{
    static constexpr std::int32_t SINGLE_HARMONIC = -1; // harmonicEnd of a card that names one harmonic

    base::EntityId id = 0;
    base::EntityId ringId = 0;                  // ringId
    std::int32_t harmonicId = 0;                // harmonicId, or the first harmonicId of "Sn1Tn2"
    std::int32_t harmonicEnd = SINGLE_HARMONIC; // the last harmonic of "Sn1Tn2"
    double scaleFactor = 0.0;
    double radialMoment = 0.0;
    double azimuthalMoment = 0.0;
    double axialMoment = 0.0;

    [[nodiscard]] bool isSequence() const noexcept { return harmonicEnd != SINGLE_HARMONIC; }
};

} // namespace oor::model
