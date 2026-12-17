#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <optional>

namespace oor::model
{

// method of a RealEigenMethod card: the way the eigenvalues are extracted. Lanczos and AutomaticHouseholder are the
// modern ones, the others are obsolete but still read.
enum class RealEigenMethodMethod : std::uint8_t
{
    Lanczos,              // Lanczos (the default)
    AutoHouseholder,      // AutomaticHouseholder: Householder or ModifiedHouseholder, chosen by the program
    InversePower,         // InverseIteration
    InversePowerEnhanced, // SturmInverse
    Givens,               // Givens
    ModifiedGivens,       // ModifiedGivens
    Householder,          // Householder
    ModifiedHouseholder,  // ModifiedHouseholder
    AutoGivens            // AutomaticGivens: Givens or ModifiedGivens, chosen by the program
};

// normalization of a RealEigenMethod card: how the eigenvectors are scaled.
enum class RealEigenMethodNorm : std::uint8_t
{
    Mass, // Mass: unit generalised mass (the default)
    Max,  // Maximum: unit value of the largest component of the analysis set
    Point // GeomPoint: unit value of the component normNode, normComponent
};

// One RealEigenMethod card: real eigenvalue extraction, with the method named on the card.
//
// Record: RealEigenMethod;id;method;frequency1;frequency2;estimatedModeCount;desiredModeCount;normalization;normNode;
//     normComponent
// Fields 7 and 8 of the first line are not used. The second line is optional: without it the vectors are mass
// normalised.
//
// A blank desiredModeCount stays blank: what it stands for depends on method (for SturmInverse every root in the range,
// at most 600; for InverseIteration three times estimatedModeCount; for the Householder and Givens methods all the
// roots), and a number given asks for that many roots, so no number stands for it.
struct RealEigenMethodCard
{
    base::EntityId id = 0;
    RealEigenMethodMethod method = RealEigenMethodMethod::Lanczos;
    std::optional<double> frequency1; // the frequency range, in cycles per unit time
    std::optional<double> frequency2;
    std::int32_t estimatedModeCount = 0;          // the estimate of the number of roots in the range; 0 is blank
    std::optional<std::int32_t> desiredModeCount; // the number of roots desired; empty when blank
    RealEigenMethodNorm normalization = RealEigenMethodNorm::Mass;
    base::EntityId normNode = 0;    // GeomPoint: the grid or scalar point; 0 is blank
    std::int32_t normComponent = 0; // GeomPoint: the component of a grid point (1 to 6); 0 is blank
};

} // namespace oor::model
