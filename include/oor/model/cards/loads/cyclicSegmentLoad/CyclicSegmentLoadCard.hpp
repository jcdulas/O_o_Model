#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// segmentType: which half of a segment of a dihedral cyclic symmetry model the load is on (Right or Left), blank for
// both.
enum class SegmentType : std::uint8_t
{
    Both, // blank
    Right,
    Left
};

// One CyclicSegmentLoad card: a physical load on a segment of a cyclic symmetry model, from one or two load sets.
//
// Record: CyclicSegmentLoad;id;scaleFactor;segmentId;segmentType;scaleFactor1;loadSetId1;scaleFactor2;loadSetId2
// The load on the segment is scaleFactor times (scaleFactor1 times the load set loadSetId1 plus scaleFactor2 times the
// load set loadSetId2). The second pair is optional (l2 is 0 and s2 0.0 when it is not there). scaleFactor must not be
// zero, nor scaleFactor1 and scaleFactor2 both.
struct CyclicSegmentLoadCard
{
    base::EntityId id = 0;
    double scaleFactor = 0.0;
    std::int32_t segmentId = 0; // segmentId
    SegmentType segmentType = SegmentType::Both;
    double scaleFactor1 = 0.0;
    base::EntityId loadSetId1 = 0;
    double scaleFactor2 = 0.0;
    base::EntityId loadSetId2 = 0;

    [[nodiscard]] bool hasSecond() const noexcept { return loadSetId2 != 0; }
};

} // namespace oor::model
