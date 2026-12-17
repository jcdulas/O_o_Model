#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// The default of C, the minimum yield stress.
inline constexpr double RATE_POWER_LAW_YIELD_DEFAULT_MINIMUM = 1.0E20;

// One RatePowerLawYield card (SOL 700): the rate power law yield model. The yield stress depends on the effective
// plastic strain p and on the effective strain rate r through a power of each: y = max(coefficientC, coefficientA +
// coefficientB p^coefficientN r^coefficientM). An EulerMat names the model in its id field.
//
// Record: RatePowerLawYield;id;coefficientA;coefficientB;coefficientN;coefficientM;coefficientC
// coefficientA is the initial yield stress (greater than zero, required); coefficientB (0.0) is the hardening
// parameter, coefficientN (1.0) the hardening exponent, coefficientM (1.0) the strain rate exponent and coefficientC
// (1.E20) the minimum yield stress. The format gives no sign for coefficientB, coefficientN, coefficientM and
// coefficientC, so the card only asks for finite numbers. The grid writes coefficientN and coefficientM in lower case
// and their description in upper case; the card reads and reports them as coefficientN and coefficientM.
struct RatePowerLawYieldCard
{
    base::EntityId id = 0;                                      // unique among the yield models
    double coefficientA = 0.0;                                  // initial yield stress, greater than zero
    double coefficientB = 0.0;                                  // hardening parameter
    double coefficientN = 1.0;                                  // hardening exponent
    double coefficientM = 1.0;                                  // strain rate exponent
    double coefficientC = RATE_POWER_LAW_YIELD_DEFAULT_MINIMUM; // minimum yield stress
};

} // namespace oor::model
