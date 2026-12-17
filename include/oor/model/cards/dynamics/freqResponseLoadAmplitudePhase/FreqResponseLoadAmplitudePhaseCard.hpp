#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/dynamics/DynamicLoadFields.hpp"

namespace oor::model
{

// One FreqResponseLoadAmplitudePhase card: a frequency response excitation P(f) = Acceleration * B(f) * exp(i * (phi(f)
// + phase - 2 * pi * f * tau)).
//
// Record: FreqResponseLoadAmplitudePhase;id;excitationId;delayId;delay;phaseId;phase;amplitudeTableId;amplitude;
//     phaseTableId;phaseAngle;kind
// Four fields hold an ID or a real, and each is two members here (the ID is 0 and the real 0.0 when the field is blank,
// and at most one of them is set):
//  - delayId/delay: the ID of a DynamicLoadDelay card (delayId) or a fixed time delay (delay);
//  - phaseId/phase: the ID of a DynamicLoadPhase card (phaseId) or a fixed phase angle in degrees (phase);
//  - amplitudeTableId/RB: the ID of the TableDynamic that gives B(f) (amplitudeTableId) or a constant B (amplitude),
//    which is not
//  zero;
//  - phaseTableId/RP: the ID of the TableDynamic that gives phi(f), in degrees (phaseTableId), or a constant phi
//    (phaseAngle).
// kind is one of the first four types (no SOL 700 type).
struct FreqResponseLoadAmplitudePhaseCard
{
    base::EntityId id = 0;
    base::EntityId excitationId =
        // the set ID of a DynamicLoadScale or static load set (the set of an EnforcedMotionConstr for enforced motion)
        0;
    base::EntityId delayId = 0;
    double delay = 0.0;
    base::EntityId phaseId = 0;
    double phase = 0.0;
    base::EntityId amplitudeTableId = 0;
    double amplitude = 0.0;
    base::EntityId phaseTableId = 0;
    double phaseAngle = 0.0;
    ExcitationType kind = ExcitationType::Load;
};

} // namespace oor::model
