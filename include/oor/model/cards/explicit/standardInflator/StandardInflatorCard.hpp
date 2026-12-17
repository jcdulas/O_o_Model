#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/AirbagGas.hpp"

#include <optional>

namespace oor::model
{

// One StandardInflator card (SOL 700): a standard airbag inflator. A GasBag or an Euler coupling surface
// (EulerLagrangeCoupling) receives the gas through the InflatorInlet that names the card: the mass flow rate of the
// inflowing gas is a table of time, and so is (or is a constant) the static temperature of the gas.
//
// Record: StandardInflator;id;massFlowTableId;temperatureTableId;temperature;gasName;specificHeatRatio;
//     specificHeatVolume;gasConstant;specificHeatPressure;matId
// (a common deck puts a 0 in fields 10 and 11 of the second line as well; the layout has no such fields, and the card
// refuses a value there.) id numbers the card (unique among the inflators of every kind, which the InflatorInlet
// inflatorKindId names). massFlowTableId is the number of a TableDynamic (required), the mass flow rate against time.
// The static temperature of the inflowing gas is temperatureTableId, the number of a TableDynamic, or temperature, a
// constant: the format says that either one must be given, and the card reads them as the two forms of one field
// (exactly one of them).
//
// The gas: gasName is the ratio of the specific heats when it is a real, or the number of an InflatorGas that defines
// the gas when it is an integer (see InflatorGasName); then the constants specificHeatVolume, gasConstant and
// specificHeatPressure stay blank. Otherwise the card gives the gas constants: the format asks for two of the four (the
// ratio in gasName, specificHeatVolume, gasConstant, specificHeatPressure) and the solver derives the others. The card
// does not count them, as the GammaLawStateEquation does not.
//
// matId is the EulerMat of the inflator material, used only by the multi-material solver; the single material solver
// needs a GammaLawStateEquation equation of state instead and leaves it blank. The format allows zero, so a zero is a
// blank.
struct StandardInflatorCard
{
    base::EntityId id = 0;                      // unique number of the inflator
    base::EntityId massFlowTableId = 0;         // a TableDynamic: the mass flow rate against time
    // a TableDynamic: the static temperature against time, 0 when temperature is given
    base::EntityId temperatureTableId = 0;
    std::optional<double> temperature;          // the constant static temperature, greater than zero
    InflatorGasName gasName;                    // the ratio of the specific heats, or an InflatorGas
    std::optional<double> specificHeatVolume;   // specific heat at constant volume
    std::optional<double> gasConstant;          // gas constant
    std::optional<double> specificHeatPressure; // specific heat at constant pressure
    base::EntityId matId = 0;                   // the EulerMat of the inflator material, 0 for none
};

} // namespace oor::model
