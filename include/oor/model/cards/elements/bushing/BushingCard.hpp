#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One Bushing card: a generalized spring-and-damper element.
//
// Record: Bushing;id;propId;nodeA;nodeB;orientationNode;orientation1;orientation2;orientation3;frameId;
//     offsetFraction;offsetFrameId;offset1;offset2;offset3
//
// Field 5 is an integer (orientationNode) or a real (orientation1): `orientationNode` and `orientation` are the two
// forms. Both can be blank, then the element axis is the line from nodeA to nodeB; a zero vector is how `orientation`
// says "no vector" (an orientation of length 0 means nothing), so `orientationNode == 0` with a zero `orientation` is
// that case. nodeB blank (0) is a grounded end.
struct BushingCard
{
    static constexpr base::EntityId NO_FRAME_ID =
        -1; // frameId blank: the element system comes from orientationNode or orientation
    static constexpr base::EntityId NO_OFFSET_FRAME_ID =
        -1; // offsetFrameId blank or -1: the spring-damper is on the line nodeA-nodeB
    static constexpr double DEFAULT_S = 0.5;

    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;

    base::EntityId orientationNode = 0;     // the grid point that gives the orientation vector; 0: none
    std::array<double, 3> orientation =
        {}; // orientation1 orientation2 orientation3: the orientation vector; all zero: none

    base::EntityId frameId = NO_FRAME_ID; // NO_FRAME_ID: blank; 0 is the basic system
    double offsetFraction =
        DEFAULT_S; // location of the spring-damper along nodeA-nodeB, used when offsetFrameId is NO_OFFSET_FRAME_ID
    base::EntityId offsetFrameId = NO_OFFSET_FRAME_ID;
    std::array<double, 3> offset = {}; // offset1 offset2 offset3: the spring-damper offset in the system offsetFrameId

    [[nodiscard]] bool hasVector() const noexcept
    {
        return orientation[0] != 0.0 || orientation[1] != 0.0 || orientation[2] != 0.0;
    }
};

} // namespace oor::model
