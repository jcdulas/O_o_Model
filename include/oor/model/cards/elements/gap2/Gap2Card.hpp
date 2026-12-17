#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One Gap2 card: a gap or friction element between two grid points.
//
// Record: Gap2;id;propId;nodeA;nodeB;orientationNode;orientation1;orientation2;orientation3;frameId
//
// Field 5 is an integer (orientationNode) or a real (orientation1): `orientationNode` and `orientation` are the two
// forms. A zero vector is how `orientation` says "no vector" (an orientation of length 0 means nothing), so
// `orientationNode == 0` with a zero `orientation` is the blank form, where the element axis is the line from nodeA to
// nodeB. orientation2 and orientation3 are read whether or not orientation1 is there (a deck that gives only
// orientation3 means the vector (0, 0, orientation3)). frameId is the element coordinate system and must be given when
// nodeA and nodeB are coincident.
struct Gap2Card
{
    static constexpr base::EntityId NO_FRAME_ID =
        -1; // frameId blank: the element system comes from orientationNode or orientation

    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;

    base::EntityId orientationNode = 0;     // the grid point that gives the orientation vector; 0: none
    std::array<double, 3> orientation =
        {}; // orientation1 orientation2 orientation3: the orientation vector; all zero: none

    base::EntityId frameId = NO_FRAME_ID; // NO_FRAME_ID: blank; 0 is the basic system

    [[nodiscard]] bool hasVector() const noexcept
    {
        return orientation[0] != 0.0 || orientation[1] != 0.0 || orientation[2] != 0.0;
    }
};

} // namespace oor::model
