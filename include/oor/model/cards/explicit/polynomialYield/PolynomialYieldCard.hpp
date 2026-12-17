#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// The default of maxYieldStress: no upper bound on the yield stress.
inline constexpr double POLYNOMIAL_YIELD_NO_LIMIT = 1.0E20;

// One PolynomialYield card (SOL 700): the polynomial yield model. The yield stress is a polynomial of the effective
// plastic strain p, cut off at maxYieldStress: y = min(maxYieldStress, coefficientA + coefficientB p + coefficientC p^2
// + coefficientD p^3 + coefficientE p^4 + coefficientF p^5). An EulerMat names the model in its id field.
//
// Record: PolynomialYield;id;coefficientA;coefficientB;coefficientC;coefficientD;coefficientE;coefficientF;
//     maxYieldStress
// coefficientA is the initial yield stress (greater than zero, required); coefficientB to coefficientF (0.0) are the
// coefficients of the higher terms; maxYieldStress (1.E20) is the maximum yield stress. The format gives no sign for
// the coefficients and maxYieldStress, so the card only asks for finite numbers.
struct PolynomialYieldCard
{
    base::EntityId id = 0;                             // unique among the yield models
    double coefficientA = 0.0;                         // initial yield stress, greater than zero
    double coefficientB = 0.0;                         // coefficient of p
    double coefficientC = 0.0;                         // coefficient of p^2
    double coefficientD = 0.0;                         // coefficient of p^3
    double coefficientE = 0.0;                         // coefficient of p^4
    double coefficientF = 0.0;                         // coefficient of p^5
    double maxYieldStress = POLYNOMIAL_YIELD_NO_LIMIT; // maximum yield stress
};

} // namespace oor::model
