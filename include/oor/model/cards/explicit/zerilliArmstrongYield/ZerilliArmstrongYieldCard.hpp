#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// The default of specificHeat: no heating of the material by the plastic work.
inline constexpr double ZERILLI_ARMSTRONG_YIELD_NO_LIMIT = 1.0E20;

// One ZerilliArmstrongYield card (SOL 700): the Zerilli-Armstrong yield model. With E = exp(-M T + coefficientC T
// ln(rate / referenceStrainRate)) (T the temperature, rate the effective strain rate) the yield stress is (coefficientA
// + coefficientB p^coefficientN) E for a face centred cubic metal (iron and steels) and (coefficientA + coefficientB
// p^coefficientN) + coefficientD E for a body centred cubic one (aluminum and its alloys). An EulerMat names the model
// in its id field.
//
// Record: ZerilliArmstrongYield;id;coefficientA;coefficientB;coefficientN;coefficientC;coefficientM;
//     referenceStrainRate;specificHeat;coefficientD
// The grid of the format leaves field 8 empty while the description lists specificHeat, the specific heat, between
// referenceStrainRate and coefficientD (as the other yield models with a temperature do): the card reads specificHeat
// in field 8, and coefficientD, the one field the grid puts on the second line, in field 9. coefficientA is the static
// yield parameter (greater than zero, required); coefficientB (0.0, not negative), coefficientN (0.0), coefficientC
// (1.0) and coefficientM (1.0) are the constants of the formula; referenceStrainRate is the reference strain rate per
// unit time (greater than zero, 1.0) and specificHeat the specific heat (greater than zero, 1.E20). coefficientD is the
// parameter of the body centred form: a blank coefficientD (no value, `std::optional`) defines a face centred metal, a
// coefficientD (zero included) a body centred one. The grid writes coefficientN and coefficientM in lower case; the
// card reads and reports them as coefficientN and coefficientM.
struct ZerilliArmstrongYieldCard
{
    base::EntityId id = 0;                                  // unique among the yield models
    double coefficientA = 0.0;                              // static yield parameter, greater than zero
    double coefficientB = 0.0;                              // hardening parameter, not negative
    double coefficientN = 0.0;                              // hardening exponent
    double coefficientC = 1.0;                              // strain rate parameter
    double coefficientM = 1.0;                              // temperature exponent
    double referenceStrainRate = 1.0;                       // reference strain rate, greater than zero
    double specificHeat = ZERILLI_ARMSTRONG_YIELD_NO_LIMIT; // specific heat, greater than zero
    std::optional<double> coefficientD;                     // body centred parameter, blank for a face centred metal
};

} // namespace oor::model
