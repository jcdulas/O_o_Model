#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace oor::model
{

// The shift function of a ViscoElasticMatTemperature card (the time-temperature shift of a thermo-rheologically simple
// material).
enum class ViscoElasticMatTemperatureShift : std::uint8_t
{
    Wlf,   // WilliamsLandelFerry (the default): Williams-Landell-Ferry, the constants wlfConstant1 and wlfConstant2
    Power, // PowerLaw: a power series of the temperature, the coefficients powerCoefficient0 to powerCoefficient10
    Nara,  // Narayanaswamy: the Narayanaswamy model, the weights naraWeight and the relaxation times naraRelaxationTime
           // of a Prony series
    User   // User: the shift function of a user subroutine
};

// One ViscoElasticMatTemperature card: the temperature dependent viscoelastic properties of the material of the
// ViscoElasticMat with the same ID (SOL 400).
//
// Record: ViscoElasticMatTemperature;id;shiftFunction;shiftReferenceTemperature;activationEnergy;structuralFraction;
//     temperatureDifference;referenceTemperature;termCount;wlfConstant1;wlfConstant2;<series: seriesTerm>
// A series starts on a line of its own and goes on eight values to a line. activationEnergy, structuralFraction,
// temperatureDifference and referenceTemperature are used by Narayanaswamy only (a real with no default, so they are
// required there); termCount is the number of terms of the PowerLaw series (1 to 11) and of the Narayanaswamy series.
// wlfConstant1 and wlfConstant2 are the WilliamsLandelFerry constants, 0.0 for the other functions (the format asks for
// the line to be there because a blank line is dropped); a card of the User function may stop after the first line.
// fictiveTemperatureOption is 1 (the initial temperature), 2 (the reference temperature of the structural relaxation)
// or 3 (0.0, the default when the field is absent).
struct ViscoElasticMatTemperatureCard
{
    static constexpr int MAX_POWER_TERMS = 11;

    base::EntityId id = 0; // the ViscoElasticMat that the card extends
    ViscoElasticMatTemperatureShift shift = ViscoElasticMatTemperatureShift::Wlf;
    double shiftReferenceTemperature = 0.0;
    std::optional<double> activationEnergy;
    std::optional<double> structuralFraction;
    std::optional<double> temperatureDifference;
    std::optional<double> referenceTemperature;
    int termCount = 0;
    double wlfConstant1 = 0.0;
    double wlfConstant2 = 0.0;
    std::vector<double> powerCoefficients;   // PowerLaw: powerCoefficient0 to powerCoefficient(termCount-1)
    std::vector<double> naraWeights;         // Narayanaswamy: naraWeight0 to naraWeight(termCount-1)
    std::vector<double> naraRelaxationTimes; // Narayanaswamy: naraRelaxationTime0 to naraRelaxationTime(termCount-1)
    std::optional<int> fictiveTemperatureOption;
};

} // namespace oor::model
