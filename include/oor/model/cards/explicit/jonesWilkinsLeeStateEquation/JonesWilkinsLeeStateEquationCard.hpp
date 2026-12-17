#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One JonesWilkinsLeeStateEquation card (SOL 700): the Jones-Wilkins-Lee equation of state of the detonation products
// of a high explosive, with an optional afterburning term. An EulerMat names it in its id field, and a
// SphericalDetonation gives the detonation model.
//
// Record: JonesWilkinsLeeStateEquation;id;coefficientA;coefficientB;coefficientR1;coefficientR2;omega;
//     initialPressure;afterburnEnergy;afterburnRate;coefficientM;coefficientN
// The grid of the format calls the first field matId and its list of fields calls it id: it is the number of the
// equation of state. The format gives every constant as a real with the default 0.0, and afterburnEnergy as zero or
// more; the format says the constants afterburnEnergy, a, m and n are zero by default. The card reads them all as reals
// that are zero when blank and gives no range except afterburnEnergy >= 0. The afterburning rate is a (1 - lambda)^m
// p^n, so field 9 and field 2 are both an "a" of the format: the first is the constant coefficientA of the pressure
// (`a`), the second the rate coefficient (`aBurn`, `a_burn` in Python and afterburnRate in the messages). Afterburning
// takes place only when afterburnEnergy, a, m and n are all positive; that is a rule of the model, the card accepts any
// combination.
struct JonesWilkinsLeeStateEquationCard
{
    base::EntityId id = 0;     // unique among the equations of state
    double coefficientA =
        0.0; // constants coefficientA, coefficientB, coefficientR1, coefficientR2 and omega of the pressure
    double coefficientB = 0.0;
    double coefficientR1 = 0.0;
    double coefficientR2 = 0.0;
    double omega = 0.0;
    double initialPressure = 0.0; // initial pressure
    double afterburnEnergy = 0.0; // afterburning energy constant, not negative
    double afterburnRate = 0.0;   // afterburning rate coefficient (the second line's a)
    double coefficientM = 0.0;    // afterburning exponent of (1 - lambda)
    double coefficientN = 0.0;    // afterburning exponent of the pressure
};

} // namespace oor::model
