#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// The default of the hydrodynamic volume limit of a PolynomialStateEquation.
inline constexpr double POLYNOMIAL_STATE_EQUATION_VOLUME_LIMIT_DEFAULT = 1.1;

// One PolynomialStateEquation card (SOL 700): the polynomial equation of state of a solid. In compression (mu > 0, mu =
// rho / rho0 - 1) the pressure is a1 mu + a2 mu^2 + a3 mu^3 + (b0 + b1 mu + b2 mu^2 + b3 mu^3) rho0 e; in tension it is
// a1 mu + (b0 + b1 mu) rho0 e. An EulerMat names it in its id field.
//
// Record: PolynomialStateEquation;id;coefficientA1;coefficientA2;coefficientA3;coefficientB0;coefficientB1;
//     coefficientB2;coefficientB3;volumeLimit;viscosity
// Every coefficient is a real, zero when blank (coefficientA1 is the bulk modulus of the linear law). volumeLimit is
// the hydrodynamic volume limit: when the relative volume rho0 / rho goes beyond it the pressure is cut off (and with
// the HydroVolumeFailure parameter the element fails); it must exceed 1 and is 1.1 when blank. viscosity is the
// viscosity coefficient, zero when blank. The format gives no range for the coefficients or for viscosity, so the card
// checks only that they are finite.
struct PolynomialStateEquationCard
{
    base::EntityId id = 0; // unique among the equations of state
    double coefficientA1 = 0.0;
    double coefficientA2 = 0.0;
    double coefficientA3 = 0.0;
    double coefficientB0 = 0.0;
    double coefficientB1 = 0.0;
    double coefficientB2 = 0.0;
    double coefficientB3 = 0.0;
    double volumeLimit = POLYNOMIAL_STATE_EQUATION_VOLUME_LIMIT_DEFAULT; // hydrodynamic volume limit, greater than 1
    double viscosity = 0.0;                                              // viscosity coefficient
};

} // namespace oor::model
