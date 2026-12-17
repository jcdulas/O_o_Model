#pragma once

#include "oor/model/core/Model.hpp"
#include "oor/model/design/DesignModel.hpp"
#include "oor/model/design/DesignUpdate.hpp"

#include <vector>

namespace oor::analysis
{

// The grid point moves the DesignNodeMove cards give at a design point.
//
// a grid point moves by the sum, over the DesignNodeMove cards that name it, of coefficient * (X - X0) * N, X the value
// of the design variable at the point, X0 its initial value (initialValue) and N the vector (directionX, directionY,
// directionZ) given in the system frameId. N is taken as written (the format does not make it a unit vector) and, in a
// cylindrical or spherical frameId, along the directions of that system at the grid point. The move is computed in the
// basic system and written to the grid point in its positionFrameId system (the positions that depend on the grid
// point, those of a system by nodes it defines, follow).
//
// A DesignNodeMove is not applicable when its design variable or its grid point does not exist, when the point is not a
// Node (the format also allows a GeomPoint), when frameId does not exist, or when the grid point moves and its
// positionFrameId system is defined by grid points that move too (its new coordinates would depend on the order of the
// moves).
class DesignShapeChange
{
public:
    // `variables` are the values of the design variables at the point, in the order of `design.variables()` (the
    // dependent ones from their DesignVarLink: DesignModel::evaluate). The cards that are not applicable are in
    // `skipped`, with their reason in `problems`.
    [[nodiscard]] static model::DesignShapeUpdate compute(const model::Model& model, const model::DesignModel& design,
                                                          const std::vector<double>& variables);
};

} // namespace oor::analysis
