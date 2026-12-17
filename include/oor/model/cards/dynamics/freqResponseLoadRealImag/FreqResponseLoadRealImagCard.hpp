#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/dynamics/DynamicLoadFields.hpp"

namespace oor::model
{

// One FreqResponseLoadRealImag card: a frequency response excitation P(f) = Acceleration * (C(f) + i * Displacement(f))
// * exp(i * (phi - 2 * pi * f
// * tau)).
//
// Record: FreqResponseLoadRealImag;id;excitationId;delayId;delay;phaseId;phase;realTableId;realValue;
//     imaginaryTableId;imaginaryValue;kind
// Four fields hold an ID or a real, and each is two members here (the ID is 0 and the real 0.0 when the field is blank,
// and at most one of them is set):
//  - delayId/delay: the ID of a DynamicLoadDelay card (delayId) or a fixed time delay (delay);
//  - phaseId/phase: the ID of a DynamicLoadPhase card (phaseId) or a fixed phase angle in degrees (phase);
//  - realTableId/RC: the ID of the TableDynamic that gives components(f) (realTableId) or a constant components
//    (realValue);
//  - imaginaryTableId/RD: the same for Displacement(f) (imaginaryTableId, imaginaryValue).
// realTableId/RC or imaginaryTableId/RD may be blank, but not both. kind is one of the first four types (no SOL 700
// type).
struct FreqResponseLoadRealImagCard
{
    base::EntityId id = 0;
    base::EntityId excitationId =
        // the set ID of a DynamicLoadScale or static load set (the set of an EnforcedMotionConstr for enforced motion)
        0;
    base::EntityId delayId = 0;
    double delay = 0.0;
    base::EntityId phaseId = 0;
    double phase = 0.0;
    base::EntityId realTableId = 0;
    double realValue = 0.0;
    base::EntityId imaginaryTableId = 0;
    double imaginaryValue = 0.0;
    ExcitationType kind = ExcitationType::Load;
};

} // namespace oor::model
