#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace oor::model
{

// methodName of a complex eigenvalue extraction. InverseIteration, HessenbergMethod and ComplexLanczos are the methods
// the methodName field lists; ImplicitRestartedArnoldi is a method the format accepts although that field does not list
// it; DeterminantMethod is the determinant method that the format of ComplexEigenPoles names (poles come from the
// ComplexEigenPoles cards of the same ID).
enum class ComplexMethod : std::uint8_t
{
    Inv,  // InverseIteration: inverse power
    Hess, // HessenbergMethod: upper Hessenberg
    Clan, // ComplexLanczos: complex Lanczos
    Iram, // ImplicitRestartedArnoldi: implicitly restarted Arnoldi
    Det   // DeterminantMethod: determinant method
};

// norm of a complex eigenvalue extraction: how the eigenvectors are scaled.
enum class ComplexNorm : std::uint8_t
{
    Max,  // Maximum: the largest component is one (the default)
    Point // GeomPoint: the component of point normNode and component normComponent is one
};

// One continuation line of a ComplexEigenMethod card: a search region of the complex plane (or, for ComplexLanczos, a
// shift point), in the field layout of the method of the card.
//
// Region form (InverseIteration, DeterminantMethod, HessenbergMethod, ImplicitRestartedArnoldi):  alphaA omegaA alphaB
// omegaB regionWidth estimatedModeCount desiredModeCount   (fields 9 to 15 of the line) Block Lanczos form
// (ComplexLanczos):           alphaA omegaA maximumBlockSize initialBlockSize solveInterval (blank) shiftModeCount A
// member of the other form holds its default and is not written. A blank desiredModeCount of an InverseIteration region
// is 3 * estimatedModeCount (table 9-11): stored resolved. 0 is a blank estimatedModeCount or desiredModeCount.
struct ComplexEigenMethodRegion
{
    double alphaA = 0.0; // the real part of the region's first end point, or of the shift point
    double omegaA = 0.0; // the imaginary part
    double alphaB = 0.0; // the second end point (region form)
    double omegaB = 0.0;
    double regionWidth = 1.0;            // the width of the region (region form)
    std::int32_t estimatedModeCount = 0; // the estimated number of roots in the region (region form)
    double maximumBlockSize = 7.0;       // the maximum block size (block Lanczos; a real by the format)
    double initialBlockSize = 2.0;       // the initial block size (block Lanczos; a real by the format)
    std::int32_t solveInterval = 5;      // the frequency of solves (block Lanczos)
    std::int32_t desiredModeCount = 0;   // the number of roots wanted
};

// One ComplexEigenMethod card: the data of a complex eigenvalue extraction (selected by ComplexEigenMethodSelection in
// Case Control).
//
// Record: ComplexEigenMethod;id;methodName;norm;normNode;normComponent;convergenceTolerance;desiredModeCount0;
//     <regions: alphaA;omegaA;alphaB;omegaB;regionWidth;estimatedModeCount;desiredModeCount>
// desiredModeCount0 is the number of roots wanted when there is no continuation line; with lines desiredModeCount is on
// them (the card keeps what it was given and does not refuse both). A blank convergenceTolerance is the default of the
// method: nothing is stored for it. normNode and normComponent are the point of norm = Point, the format requires them
// there and nowhere else.
struct ComplexEigenMethodCard
{
    base::EntityId id = 0;
    ComplexMethod methodName = ComplexMethod::Inv;
    ComplexNorm norm = ComplexNorm::Max;
    base::EntityId normNode = 0;                // grid or scalar point of norm = Point; 0 is blank
    std::int32_t normComponent = 0;             // its component; 0 is blank
    std::optional<double> convergenceTolerance; // the convergence criterion; blank is the default of the method
    std::int32_t desiredModeCount0 = 0;         // the number of roots wanted; 0 is blank
    std::vector<ComplexEigenMethodRegion> regions;
};

} // namespace oor::model
