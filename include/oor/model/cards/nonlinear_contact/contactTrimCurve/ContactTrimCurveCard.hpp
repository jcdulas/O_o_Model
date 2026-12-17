#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One ContactTrimCurve card: the geometry of a trimming curve of a NURBS surface of a rigid contact body. A
// ContactNurbsSurface names it in its AeroTrim list.
//
// Record: ContactTrimCurve;id;pointCount;order;subdivisions;<keyed sections>
//   Coordinates;<coordinates: coordinate>
//   HomogeneousCoordinates;<homogeneousWeights: homogeneousWeight>
//   KnotVector;<knots: knot>
// each list on lines of its own: NPTUtrim points of the isoparametric space (two coordinates each), one homogeneous
// coordinate for each, and NPTUtrim + NORUtrim knots.
struct ContactTrimCurveCard
{
    base::EntityId id = 0;           // IDtrim: unique among the trimming curves
    std::int32_t pointCount = 0;     // NPTUtrim: the control points
    std::int32_t order = 0;          // NORUtrim: the order
    std::int32_t subdivisions = 0;   // NSUBtrim: the subdivisions
    std::vector<double> coordinates; // coordinates: x and y of each point in the isoparametric space
    std::vector<double> homogeneous; // homogeneous
    std::vector<double> knots;       // knots
};

} // namespace oor::model
