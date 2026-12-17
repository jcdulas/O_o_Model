#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <vector>

namespace oor::model
{

// One GeneralMatrix card: a general element, given by a stiffness [stiffness] or flexibility [Flexibility] matrix on a
// list of degrees of freedom, and optionally a second list of degrees of freedom {dependentPoint} with a matrix
// [dependencyMatrix] that relates the two.
//
// Record: GeneralMatrix;id;<independentDofs: independentPoint;independentComponent>;<keyed sections>
//   DependentDofs;<dependentDofs: dependentPoint;dependentComponent>
//   Stiffness;<stiffnessMatrix: stiffness>
//   Flexibility;<flexibilityMatrix: stiffness>
//   Dependency;<dependencyMatrix: dependencyMatrix>
//
// The values are kept as the card has them: `stiffnessMatrix` holds the lower triangle by columns from the diagonal (n
// (n + 1) / 2 values for n degrees of freedom in {independentPoint}), `dependencyMatrix` the n x m values of
// [dependencyMatrix] by rows (empty: no [dependencyMatrix] on the card).
struct GeneralMatrixCard
{
    base::EntityId id = 0;
    // A degree of freedom is (grid point or scalar point ID, component); the component is 0 at a scalar point.
    std::vector<std::array<base::EntityId, 2>> independentDofs;
    std::vector<std::array<base::EntityId, 2>> dependentDofs;
    bool isFlexibility = false; // "Flexibility" instead of "stiffness"
    std::vector<double> stiffnessMatrix;
    std::vector<double> dependencyMatrix;
};

} // namespace oor::model
