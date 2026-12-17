#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AcousticSourceLoad card: an acoustic source given as power against frequency (selected by DynamicLoadCombination
// like a FreqResponseLoadRealImag or FreqResponseLoadAmplitudePhase card).
//
// Record: AcousticSourceLoad;id;excitationId;delayId;delay;phaseId;phase;powerTableId;power;density;bulkModulus
// Three fields hold an ID or a real, and each is two members here (the ID is 0 and the real 0.0 when the field is
// blank, and at most one of them is set):
//  - delayId/delay: the ID of a DynamicLoadDelay card (delayId) or a fixed time delay (delay);
//  - phaseId/phase: the ID of a DynamicLoadPhase card (phaseId) or a fixed phase angle in degrees (phase);
//  - powerTableId/RP: the ID of the TableDynamic that gives the power point(f) (powerTableId) or a constant power
//    (power, not zero).
// density (the density) and bulkModulus (the bulk modulus) of the fluid are positive. The excitationId names a
// DynamicLoadScale set or the ScalarPointLoad set a StaticLoadSequence picks.
struct AcousticSourceLoadCard
{
    base::EntityId id = 0;
    base::EntityId excitationId = 0;
    base::EntityId delayId = 0;
    double delay = 0.0;
    base::EntityId phaseId = 0;
    double phase = 0.0;
    base::EntityId powerTableId = 0;
    double power = 0.0;
    double density = 0.0;
    double bulkModulus = 0.0;
};

} // namespace oor::model
