#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/dynamics/DynamicLoadFields.hpp"

namespace oor::model
{

// One TransientFormulaLoad card: a transient excitation given by a formula, for time1 <= t <= time2 and zero elsewhere:
//   phase(t) = Acceleration * t'^exponentB * exp(coefficientC * t') * cos(2 * pi * frequency * t' + phase),   with t' =
//   t - time1 - tau.
//
// Record: TransientFormulaLoad;id;excitationId;delayId;delay;kind;time1;time2;frequency;phase;coefficientC;exponentB;
//     initialDisplacementFactor;initialVelocityFactor
// delayId/delay holds the ID of a DynamicLoadDelay card (delayId) or a fixed delay (delay); both blank is no delay.
// excitationId is the set ID of a DynamicLoadScale or of a static load set for an applied load (the set of an
// EnforcedMotionConstr for an enforced motion).
//
// A blank time2 is time1 (the format gives no default), so time2 is stored resolved and always written.
struct TransientFormulaLoadCard
{
    base::EntityId id = 0;
    base::EntityId excitationId = 0;
    base::EntityId delayId = 0; // delayId; 0 is blank
    double delay = 0.0;         // delay
    ExcitationType kind = ExcitationType::Load;
    double time1 = 0.0; // the time constants
    double time2 = 0.0;
    double frequency = 0.0;                 // frequency, in cycles per unit time
    double phase = 0.0;                     // phase, in degrees
    double coefficientC = 0.0;              // the exponential coefficient
    double exponentB = 0.0;                 // the growth coefficient
    double initialDisplacementFactor = 0.0; // factor for the initial displacements of the enforced degrees of freedom
    double initialVelocityFactor = 0.0;     // factor for their initial velocities
};

} // namespace oor::model
