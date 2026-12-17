#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// The defaults of a TanimuraMimuraYield that are not zero: the specific heat and the melt temperature are 1.E20 (no
// heating, no melting), the room temperature is 293, the quasi-static and the reference strain rates, the critical
// yield stress and the strain rate exponent are 1.
inline constexpr double TANIMURA_MIMURA_YIELD_NO_LIMIT = 1.0E20;
inline constexpr double TANIMURA_MIMURA_YIELD_ROOM_TEMPERATURE = 293.0;

// One TanimuraMimuraYield card (SOL 700): the Tanimura-Mimura yield model, for metals over a wide range of strain
// rates. The yield stress depends on the effective plastic strain, on the strain rate (against a quasi-static and a
// reference rate) and on the temperature (between the room and the melt temperature). An EulerMat names the model in
// its id field.
//
// Record: TanimuraMimuraYield;id;coefficientA;coefficientB;coefficientC;coefficientD;coefficientM;
//     quasiStaticStrainRate;specificHeat;meltTemperature;roomTemperature;criticalStress;coefficientE;coefficientK;
//     referenceStrainRate
// coefficientA is the static yield parameter (greater than zero, required). coefficientB (0.0), coefficientC (0.0),
// coefficientD (0.0), coefficientM (0.0, the temperature exponent), coefficientE (0.0) and coefficientK (1.0, the
// strain rate exponent) are the constants of the formula. quasiStaticStrainRate (1.0) is the quasi-static strain rate,
// referenceStrainRate (1.0) the reference strain rate (both per unit time) and criticalStress (1.0) the critical yield
// stress, all three greater than zero. specificHeat is the specific heat (greater than zero, 1.E20), meltTemperature
// the melt temperature (1.E20) and roomTemperature the room temperature (293.0). The format gives no sign for the other
// constants, so the card only asks for finite numbers there.
struct TanimuraMimuraYieldCard
{
    base::EntityId id = 0;                                           // unique among the yield models
    double coefficientA = 0.0;                                       // static yield parameter, greater than zero
    double coefficientB = 0.0;                                       // hardening parameter
    double coefficientC = 0.0;                                       // strain rate parameter coefficientC
    double coefficientD = 0.0;                                       // strain rate parameter coefficientD
    double coefficientM = 0.0;                                       // temperature exponent
    double quasiStaticStrainRate = 1.0;                              // quasi-static strain rate, greater than zero
    double specificHeat = TANIMURA_MIMURA_YIELD_NO_LIMIT;            // specific heat, greater than zero
    double meltTemperature = TANIMURA_MIMURA_YIELD_NO_LIMIT;         // melt temperature
    double roomTemperature = TANIMURA_MIMURA_YIELD_ROOM_TEMPERATURE; // room temperature
    double criticalStress = 1.0;                                     // critical yield stress, greater than zero
    double coefficientE = 0.0;                                       // strain rate parameter coefficientE
    double coefficientK = 1.0;                                       // strain rate exponent
    double referenceStrainRate = 1.0;                                // reference strain rate, greater than zero
};

} // namespace oor::model
