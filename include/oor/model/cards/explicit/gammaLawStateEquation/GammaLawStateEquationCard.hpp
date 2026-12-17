#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// One GammaLawStateEquation card (SOL 700): the gamma law equation of state of a gas, p = (gamma - 1) rho e. An
// EulerMat names it in its id field.
//
// Record: GammaLawStateEquation;id;gammaCoefficient;gasConstant;specificHeatVolume;specificHeatPressure;viscosity
// gammaCoefficient is the ratio of the specific heats and gasConstant, specificHeatVolume and specificHeatPressure are
// the gas constants: the format ties the four together (gamma = cp / cv, gasConstant = cp - cv), so a card gives the
// ratio or two of the constants, and the temperature of the gas is computed when a constant is given. A blank field is
// a quantity the card does not give. viscosity is the dynamic viscosity (zero or blank: no viscous stresses). The
// solver derives the missing values, so the card does not check that the given ones agree.
struct GammaLawStateEquationCard
{
    base::EntityId id = 0;                      // unique among the equations of state
    std::optional<double> gammaCoefficient;     // ratio of the specific heats, greater than zero
    std::optional<double> gasConstant;          // gas constant, greater than zero
    std::optional<double> specificHeatVolume;   // specific heat at constant volume, greater than zero
    std::optional<double> specificHeatPressure; // specific heat at constant pressure, greater than zero
    std::optional<double> viscosity;            // dynamic viscosity, not negative
};

} // namespace oor::model
