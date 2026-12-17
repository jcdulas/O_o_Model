#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// method of a buckling analysis: inverse power or enhanced inverse power. The format gives no default and
// asks for one of the two words; this card accepts a blank, as "not given".
enum class BucklingMethod : std::uint8_t
{
    NotGiven, // blank
    Inv,      // InverseIteration
    Sinv      // SturmInverse
};

// norm of a buckling analysis: how the eigenvectors are scaled.
enum class BucklingNorm : std::uint8_t
{
    Max,  // Maximum: the largest component is one (the default)
    Point // GeomPoint: the component of point normNode and component normComponent is one
};

// One BucklingEigenMethod card: the data for a buckling analysis (selected by method in Case Control, with
// LanczosEigenMethod).
//
// Record: BucklingEigenMethod;id;method;lowerEigenvalue;upperEigenvalue;estimatedModeCount;desiredPositiveModeCount;
//     desiredNegativeModeCount;norm;normNode;normComponent
// The eigenvalue range of interest is [lowerEigenvalue, upperEigenvalue]. estimatedModeCount estimates the roots in the
// positive range (not used by SturmInverse); desiredPositiveModeCount and desiredNegativeModeCount are the roots wanted
// in the positive and the negative range, 3 * estimatedModeCount when blank: stored resolved (0 is a blank
// estimatedModeCount, desiredPositiveModeCount or desiredNegativeModeCount that has nothing to resolve from) and
// written when not zero. normNode and normComponent are the point for norm = GeomPoint: the format asks for them only
// then, and this card does not refuse them with Maximum.
struct BucklingEigenMethodCard
{
    base::EntityId id = 0;
    BucklingMethod method = BucklingMethod::NotGiven;
    double lowerEigenvalue = 0.0;
    double upperEigenvalue = 0.0;
    std::int32_t estimatedModeCount = 0;
    std::int32_t desiredPositiveModeCount = 0;
    std::int32_t desiredNegativeModeCount = 0;
    BucklingNorm norm = BucklingNorm::Max;
    base::EntityId normNode = 0;    // grid or scalar point of norm = Point; 0 is blank
    std::int32_t normComponent = 0; // its component; 0 is blank
};

} // namespace oor::model
