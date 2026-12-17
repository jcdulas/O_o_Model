#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <vector>

namespace oor::model
{

// One AccelNodeLoad card: a static acceleration load on individual grid points. The acceleration is the vector
// (directionX, directionY, directionZ) of coordinate system frameId, scaled so that its magnitude is magnitude times
// the magnitude of that vector. The load does not act on the mass of scalar points, and the format says it is not
// supported with superelements.
//
// Record: AccelNodeLoad;id;frameId;magnitude;directionX;directionY;directionZ;<nodes: nodeId>
// The list takes "a Through b" and "a Through b By n". id is a load set ID shared by the cards of the set (it may not
// be the id of any other load entry). frameId defaults to the basic system (0). magnitude is required; the N fields
// default to 0.0 and not all of them may be zero. A run goes up and a By is a positive increment (a common deck lists 1
// 2 3 and then 4 Through 10 By 2). The list is the one of ContactRuns, a helper for IDs with Through and By that any
// card of the library may use: the card keeps a run as a run.
struct AccelNodeLoadCard
{
    base::EntityId id = 0;
    base::EntityId frameId = 0; // 0 is the basic coordinate system
    double magnitude = 0.0;     // the scale factor of the vector
    double directionX = 0.0;    // the acceleration vector, at least one component is not zero
    double directionY = 0.0;
    double directionZ = 0.0;
    std::vector<ContactRun> grids; // the grid points, at least one
};

} // namespace oor::model
