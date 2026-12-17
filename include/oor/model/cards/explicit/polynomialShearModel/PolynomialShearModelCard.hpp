#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One PolynomialShearModel card (SOL 700): an elastic shear model whose modulus is a cubic polynomial of the effective
// plastic shear strain gamma: shearModulus = shearModulus0 + shearModulus1 gamma + shearModulus2 gamma^2 +
// shearModulus3 gamma^3. An EulerMat names it in its id field.
//
// Record: PolynomialShearModel;id;shearModulus0;shearModulus1;shearModulus2;shearModulus3
// The four coefficients are reals, zero when blank; the format gives no range for them (a hardening law may have
// negative coefficients), so the card checks only that they are finite.
struct PolynomialShearModelCard
{
    base::EntityId id = 0; // unique among the shear models
    double shearModulus0 = 0.0;
    double shearModulus1 = 0.0;
    double shearModulus2 = 0.0;
    double shearModulus3 = 0.0;
};

} // namespace oor::model
