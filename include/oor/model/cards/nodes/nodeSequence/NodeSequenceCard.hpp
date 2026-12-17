#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// A point and the sequence number it is given.
struct SequencedPoint
{
    base::EntityId node = 0; // node<i>: a grid or scalar point
    double sequence =
        0.0; // sequenceId<i>: an integer, or a real that puts the point between two others (15.6 follows 15)

    [[nodiscard]] bool operator==(const SequencedPoint&) const noexcept = default;
};

// One NodeSequence card: the sequence in which grid and scalar points are ordered (manual resequencing).
//
// Record: NodeSequence;<points: node;sequenceId>
// From one to four points. sequenceId is an integer or a real greater than zero; both are kept as a real, and the
// writer writes a whole number as an integer (a sequenceId of 20. and one of 20 are the same sequence number). The card
// has no ID.
struct NodeSequenceCard
{
    std::vector<SequencedPoint> points;
};

} // namespace oor::model
