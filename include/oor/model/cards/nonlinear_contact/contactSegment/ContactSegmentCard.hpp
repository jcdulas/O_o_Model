#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One ContactSegment card: a segment of a contact surface of SOL 700 given by the grid points of an element face. The
// segments with the same surfaceId make the surface that the surfaceId of a ContactBody names.
//
// Record: ContactSegment;id;surfaceId;node1;node2;node3;node4
struct ContactSegmentCard
{
    base::EntityId id = 0;                 // the segment number: unique among the ContactSegment cards of the model
    base::EntityId surfaceId = 0;          // the surface the segment belongs to
    std::array<base::EntityId, 4> nodes{}; // node1 to node4; node4 is 0 for a triangle
};

} // namespace oor::model
