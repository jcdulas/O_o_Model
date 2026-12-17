#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/optimisation/ShapeTerms.hpp"

#include <vector>

namespace oor::model
{

// One DesignBoundaryShape card: a boundary shape vector, as a combination of the vectors that the load sequences of an
// auxiliary model give.
//
// Record: DesignBoundaryShape;designVarId;auxiliaryModified;column1;scaleFactor1;column2;scaleFactor2;column3;
//     scaleFactor3
// designVarId is a DesignVar; auxiliaryModified the number of the auxiliary model (the AuxiliaryModelSelection of a
// Case Control command and of a [model;AuxiliaryModel] part); columns<i> a load sequence of that model. Several cards
// add their vectors. No ID.
struct DesignBoundaryShapeCard
{
    base::EntityId designVarId = 0;
    base::EntityId auxiliaryModified = 0;
    std::vector<ShapeTerm> terms; // one to three
};

} // namespace oor::model
