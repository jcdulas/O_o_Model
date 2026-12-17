#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// method (field 2): how the mass flow rate of the inflator is calculated from the tank test: from the average
// temperature of the gas (AverageTemperatureMethod) or from the pressure measured in the inflator (InfinitePressure).
enum class TankTestInflatorMethod : std::uint8_t
{
    AverageTemperature,
    InflatorPressure
};
inline constexpr std::array<std::string_view, 2> TANK_TEST_INFLATOR_METHOD_WORDS{"AverageTemperatureMethod",
                                                                                 "InfinitePressure"};

// One TankTestInflator card (SOL 700): an inflator described by what a tank test measured: the pressure in the tank
// against time gives the mass flow rate and the temperature of the gas that the inflator blows into a GasBag or an
// Euler coupling surface (EulerLagrangeCoupling) through the InflatorInlet that names the card. With an Euler domain it
// works only with the single material hydrodynamic solver and a GammaLawStateEquation equation of state.
//
// Record: TankTestInflator;id;method;tankPressureTableId;tankVolume;inflatorMass;initialPressure;endPressure;
//     initialTemperature;endTemperature;gammaCoefficient;specificHeatVolume;gasConstant;specificHeatPressure;
//     inflatorPressureTableId;inflatorPressure;inflatorTemperature;inflatorArea;tankPressureScale;
//     inflatorPressureScale
// (the format draws the ratio of the specific heats and the two specific heats as symbols; gammaCoefficient,
// specificHeatVolume and specificHeatPressure are the names the other gas cards give them; the grid also spells
// endPressure as ENDTPRES.) id numbers the card (unique among the inflators of every kind, which the InflatorInlet
// inflatorKindId names). tankPressureTableId is the number of a TableDynamic, the tank pressure against time;
// tankVolume is the volume of the tank and inflatorMass the total mass of gas that the inflator generates.
//
// The two methods use different fields (the fields of the pressure method are given only with that method). The common
// decks, an AverageTemperatureMethod card, leaves them blank, and the card does the same: with method =
// AverageTemperatureMethod, endPressure, initialTemperature, endTemperature, inflatorPressureTableId, inflatorPressure,
// inflatorTemperature, inflatorArea, tankPressureScale and inflatorPressureScale have no value (tankPressureScale and
// inflatorPressureScale are 1.0); with method = InfinitePressure the card needs endPressure, initialTemperature,
// endTemperature, inflatorPressureTableId, inflatorPressure and inflatorArea, the format marking all six required.
// inflatorPressureTableId is the number of a TableDynamic, the inflator pressure against time. inflatorTemperature is
// the temperature of the inflowing gas, a real, or the word AtmosphereUnit (and blank) for the average temperature of
// the AverageTemperatureMethod method: the card keeps no value for AtmosphereUnit. tankPressureScale and
// inflatorPressureScale scale the two pressure tables.
//
// initialPressure is meant to be positive, but a tank that starts at zero gauge pressure is a real case: zero is
// accepted. The gas: gasConstant is required. The format asks for two of the four gas constants (gammaCoefficient,
// specificHeatVolume, gasConstant, specificHeatPressure), so one of the other three comes with it; the solver derives
// the rest, and the card does not count them, as the GammaLawStateEquation does not.
struct TankTestInflatorCard
{
    base::EntityId id = 0; // unique number of the inflator
    TankTestInflatorMethod method = TankTestInflatorMethod::AverageTemperature;
    base::EntityId tankPressureTableId = 0;     // a TableDynamic: the tank pressure against time
    double tankVolume = 0.0;                    // the volume of the tank, greater than zero
    double inflatorMass = 0.0;                  // the mass of gas the inflator generates, greater than zero
    double initialPressure = 0.0;               // the initial pressure in the tank, not negative
    std::optional<double> endPressure;        // InfinitePressure only: the pressure in the tank at the end of the table
    std::optional<double> initialTemperature; // InfinitePressure only: the initial temperature in the tank
    std::optional<double> endTemperature;     // InfinitePressure only: the temperature in the tank at the end
    std::optional<double> gammaCoefficient;     // the ratio of the specific heats
    std::optional<double> specificHeatVolume;   // specific heat at constant volume
    double gasConstant = 0.0;                   // gas constant, greater than zero
    std::optional<double> specificHeatPressure; // specific heat at constant pressure
    base::EntityId inflatorPressureTableId =
        0;                                  // InfinitePressure only: a TableDynamic, the inflator pressure against time
    std::optional<double> inflatorPressure; // InfinitePressure only: the initial pressure in the inflator
    std::optional<double>
        inflatorTemperature;            // InfinitePressure only: the temperature of the gas, nothing for AtmosphereUnit
    std::optional<double> inflatorArea; // InfinitePressure only: the area of the holes of the inflator
    double tankPressureScale = 1.0;     // InfinitePressure only: the scale factor of the tank pressure
    double inflatorPressureScale = 1.0; // InfinitePressure only: the scale factor of the inflator pressure
};

} // namespace oor::model
