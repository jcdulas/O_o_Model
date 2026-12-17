#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// The defaults of a SteinbergGuinanYield that are not zero: the specific heat and the melt temperature are 1.E20 (no
// heating, no melting), the room temperature is 293.
inline constexpr double STEINBERG_GUINAN_YIELD_NO_LIMIT = 1.0E20;
inline constexpr double STEINBERG_GUINAN_YIELD_ROOM_TEMPERATURE = 293.0;

// One SteinbergGuinanYield card (SOL 700): the Steinberg-Guinan yield model, for metals over a wide range of strain
// rates. The yield stress is a function of the effective plastic strain p, of the pressure (through the density ratio)
// and of the temperature T: with AT = coefficientA1 (1 + coefficientA3 p)^coefficientA4 it is min(coefficientA2, AT) (1
// - coefficientH (T - roomTemperature) + coefficientB p (rho / rho_ref)^(1/3)) below the melt temperature and zero
// above it. An EulerMat names the model in its id field.
//
// Record: SteinbergGuinanYield;id;coefficientA1;coefficientA2;coefficientA3;coefficientA4;coefficientH;coefficientB;
//     specificHeat;meltTemperature;roomTemperature
// coefficientA1 to coefficientA4 are the yield parameters (greater than zero, required); coefficientH (0.0) and
// coefficientB (0.0) are the other two constants of the formula; specificHeat is the specific heat (greater than zero,
// 1.E20), meltTemperature the melt temperature (1.E20) and roomTemperature the room temperature (293.0).
struct SteinbergGuinanYieldCard
{
    base::EntityId id = 0;                                            // unique among the yield models
    double coefficientA1 = 0.0;                                       // greater than zero
    double coefficientA2 = 0.0;                                       // greater than zero
    double coefficientA3 = 0.0;                                       // greater than zero
    double coefficientA4 = 0.0;                                       // greater than zero
    double coefficientH = 0.0;                                        // yield parameter
    double coefficientB = 0.0;                                        // yield parameter
    double specificHeat = STEINBERG_GUINAN_YIELD_NO_LIMIT;            // specific heat, greater than zero
    double meltTemperature = STEINBERG_GUINAN_YIELD_NO_LIMIT;         // melt temperature
    double roomTemperature = STEINBERG_GUINAN_YIELD_ROOM_TEMPERATURE; // room temperature
};

} // namespace oor::model
