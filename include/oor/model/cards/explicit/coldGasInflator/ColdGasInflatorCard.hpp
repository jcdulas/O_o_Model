#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/AirbagGas.hpp"

#include <optional>

namespace oor::model
{

// One ColdGasInflator card (SOL 700): a cold gas inflator, a tank of compressed gas that empties into a gas bag
// (GasBag) or an Euler coupling surface (EulerLagrangeCoupling) through the InflatorInlet that names the card. The tank
// volume stays constant, so the mass in it falls as the gas leaves. With an Euler domain it works only with the single
// material hydrodynamic solver and a GammaLawStateEquation equation of state.
//
// Record: ColdGasInflator;id;tankVolume;initialPressure;initialTemperature;initialMass;gasName;specificHeatRatio;
//     specificHeatVolume;gasConstant;specificHeatPressure
// id numbers the card (unique among the inflators of every kind, which the InflatorInlet inflatorKindId names).
//
// The initial state of the gas: initialPressure and initialMass are each marked required, while the format also says
// that one of them is enough (the other follows from m = p V / (gasConstant T)) and that both should not be given. The
// card takes the lenient side of both rules: it needs at least one of the two and keeps both when both are given.
//
// The gas: gasName is the ratio of the specific heats when it is a real, or the number of an InflatorGas that defines
// the gas when it is an integer (see InflatorGasName); then the constants specificHeatVolume, gasConstant and
// specificHeatPressure stay blank. Otherwise the card gives the gas constants: the format asks for two of the four (the
// ratio in gasName, specificHeatVolume, gasConstant, specificHeatPressure; they are tied by gamma =
// specificHeatPressure / specificHeatVolume and gasConstant = specificHeatPressure - specificHeatVolume, and the solver
// derives the other two). The card does not count them, as the GammaLawStateEquation does not.
struct ColdGasInflatorCard
{
    base::EntityId id = 0;                      // unique number of the inflator
    double tankVolume = 0.0;                    // the volume of the tank, greater than zero
    std::optional<double> initialPressure;      // the initial pressure in the tank, greater than zero
    double initialTemperature = 0.0;            // the initial temperature in the tank, greater than zero
    std::optional<double> initialMass;          // the initial mass of gas, greater than zero
    InflatorGasName gasName;                    // the ratio of the specific heats, or an InflatorGas
    std::optional<double> specificHeatVolume;   // specific heat at constant volume
    std::optional<double> gasConstant;          // gas constant
    std::optional<double> specificHeatPressure; // specific heat at constant pressure
};

} // namespace oor::model
