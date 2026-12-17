#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/optimisation/ShapeTerms.hpp"

#include <vector>

namespace oor::model
{

// One DesignShapeBasis card: a shape basis vector, as a combination of the columns of a displacement matrix that a
// previous static run stored (attached with the DatabaseLocate statement of the File Management Section: the card only
// names the columns).
//
// Record: DesignShapeBasis;designVarId;column1;scaleFactor1;column2;scaleFactor2;column3;scaleFactor3
// The variable designVarId is a DesignVar; several cards, or several columns, add their vectors. A card has no ID.
struct DesignShapeBasisCard
{
    base::EntityId designVarId = 0;
    std::vector<ShapeTerm> terms; // one to three
};

} // namespace oor::model
