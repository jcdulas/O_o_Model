#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// The default of coefficientFc, the factor that keeps the yield surface away from its singular point.
inline constexpr double SNOW_MULTI_SURFACE_DEFAULT_COEFFICIENT_FC = 0.99;

// One SnowMultiSurfaceYield card (SOL 700): the multi-surface yield model of snow. It is used with an EulerMat, a
// PolynomialStateEquation and an ElasticShearModel, and only by the Euler solvers with strength. Besides the deviatoric
// plastic strain the model has a volumetric one.
//
// Record: SnowMultiSurfaceYield;id;coefficientKc;coefficientT;coefficientCc;coefficientAc;coefficientBc;
//     coefficientFc;coefficientFtu;initialAlpha;coefficientDs
// coefficientKc (the friction angle parameter), coefficientT (the equivalent cohesion), coefficientCc (the shape of the
// yield surface), coefficientAc and coefficientBc (the hardening parameters in compression) are required and greater
// than zero (but see coefficientCc below). coefficientFc lies between 0 and 1 (0.99), coefficientFtu is the hydrostatic
// tensile strength (greater than zero), initialAlpha is the initial compressive volumetric plastic strain (required,
// less than zero) and coefficientDs the softening modulus (not negative, 0.0).
//
// Two decisions the format leaves open:
// - A coefficientCc of zero is accepted although the field description says greater than zero: the format also says the
//   material is then a Drucker-Prager one and that coefficientAc, coefficientBc, coefficientFc and initialAlpha are
//   ignored. In that case the card does not require coefficientAc, coefficientBc and initialAlpha (a blank one is
//   stored as 0.0 and written back as 0.) and does not check their sign.
// - A blank coefficientFtu is coefficientT / 3, which depends on coefficientT, so the card stores it resolved and
//   always writes it. The solver lowers a coefficientFtu above coefficientT / 3 to coefficientT / 3 (a common deck
//   gives one); the card keeps what the deck says.
struct SnowMultiSurfaceYieldCard
{
    base::EntityId id = 0;                                            // unique among the yield models
    double coefficientKc = 0.0;                                       // greater than zero
    double coefficientT = 0.0;                                        // greater than zero
    double coefficientCc = 0.0;                                       // not negative: zero is the Drucker-Prager case
    double ac = 0.0;                                                  // greater than zero unless coefficientCc is zero
    double bc = 0.0;                                                  // greater than zero unless coefficientCc is zero
    double coefficientFc = SNOW_MULTI_SURFACE_DEFAULT_COEFFICIENT_FC; // greater than 0 and less than 1
    double coefficientFtu = 0.0; // greater than zero, stored resolved (coefficientT / 3 when blank)
    double initialAlpha = 0.0;   // less than zero unless coefficientCc is zero
    double coefficientDs = 0.0;  // not negative
};

} // namespace oor::model
