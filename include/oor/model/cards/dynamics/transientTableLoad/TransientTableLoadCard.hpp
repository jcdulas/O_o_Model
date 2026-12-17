#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/dynamics/DynamicLoadFields.hpp"

namespace oor::model
{

// One TransientTableLoad card: a transient excitation P(t) = Acceleration * functionValue(t - tau), where functionValue
// is a table.
//
// Record: TransientTableLoad;id;excitationId;delayId;delay;kind;tableId;functionValue;initialDisplacementFactor;
//     initialVelocityFactor
// Three fields hold an ID or a real, and each is two members here:
//  - delayId/delay: the ID of a DynamicLoadDelay card (delayId) or a fixed delay (delay); both blank is no delay;
//  - tableId/F: the ID of the TableDynamic that gives functionValue(t) (tableId) or a constant functionValue (value).
// excitationId is the set ID of a DynamicLoadScale or of a static load set for an applied load (the set of an
// EnforcedMotionConstr for an enforced motion, kind other than a load), or the number of a flow boundary or
// user-defined load of SOL 700 (EulerFlowBoundary, EulerTimeFlowBoundary, EulerUserFlowBoundary, UserEnforcedVelocity),
// in which case tableId and functionValue are both blank. A TransientTableLoad with neither is read as it is; the
// validation check `load.transient-table-load-no-function` reports it when excitationId names none of those.
struct TransientTableLoadCard
{
    base::EntityId id = 0;
    base::EntityId excitationId = 0;
    base::EntityId delayId = 0; // delayId; 0 is blank
    double delay = 0.0;         // delay
    ExcitationType kind = ExcitationType::Load;
    base::EntityId tableId = 0;             // tableId; 0 is blank
    double value = 0.0;                     // functionValue
    double initialDisplacementFactor = 0.0; // factor for the initial displacements of the enforced degrees of freedom
    double initialVelocityFactor = 0.0;     // factor for their initial velocities
};

} // namespace oor::model
