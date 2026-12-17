#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One Bushing1D card: a rod-type spring and damper between two grid points.
//
// Record: Bushing1D;id;propId;nodeA;nodeB;frameId
//
// nodeB blank (0) is a grounded end. frameId is the coordinate system whose x-axis is the element axis; blank, the axis
// is the line from nodeA to nodeB. A frameId is needed when nodeA and nodeB are coincident or nodeB is blank (the
// format; a later validation looks at it, the card does not).
struct Bushing1DCard
{
    static constexpr base::EntityId NO_FRAME_ID = -1; // frameId blank: the element axis is the line nodeA-nodeB

    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;
    base::EntityId frameId = NO_FRAME_ID; // NO_FRAME_ID: blank; 0 is the basic system
};

} // namespace oor::model
