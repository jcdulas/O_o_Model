#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One GasBagSwitch card (SOL 700): the switch of an air bag from full gas dynamics (an EulerLagrangeCoupling, the
// Euler-Lagrange coupling) to the uniform pressure formulation (a GasBag). After the transition every Eulerian and
// general coupling calculation is deactivated. The EulerLagrangeCoupling and the GasBag must have the same surfaceId, a
// rule across cards that the check `explicit.gas-bag-switch-surface` verifies. No other entry of the format has this
// name.
//
// Record: GasBagSwitch;id;couplingId;gasBagId;startTime;validityPercent
// ID is the number of the card, couplingId the EulerLagrangeCoupling and gasBagId the GasBag. gasBagId has no
// "Required" on the format and a default of blank (its table says 0.0 for an integer), so a card without a GasBag is
// read. startTime is the time after which the algorithm checks whether the switch is valid: the pressures Pmax, Pmin
// and Paverage exerted on the surface must satisfy a condition that is drawn as a formula, below validityPercent / 100.
// Both startTime and validityPercent are zero or more and default to 0.0; a blank is a static default, so they are
// written blank when they are 0.0.
struct GasBagSwitchCard
{
    base::EntityId id = 0;
    base::EntityId couplingId = 0; // an EulerLagrangeCoupling
    base::EntityId gasBagId = 0;   // a GasBag, 0 when blank
    double startTime = 0.0;        // the time after which the switch is checked
    double validityPercent = 0.0;  // the value of the validity check, in percent
};

} // namespace oor::model
