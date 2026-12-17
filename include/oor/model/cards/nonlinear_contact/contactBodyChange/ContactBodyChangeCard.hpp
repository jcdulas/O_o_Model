#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <string>
#include <vector>

namespace oor::model
{

// One group of a ContactBodyChange card: a body and a range of grid points (firstNode, lastNode, increment) of it.
struct ContactBodyChangeRange
{
    base::EntityId bodyId = 0; // bodyId<i>: a ContactBody or ContactBodyWithParams
    base::EntityId firstNode =
        1; // firstNode: the starting grid ID (a minus sign marks the first range of a patch with ModuleEntryExclusion)
    base::EntityId lastNode = 0; // lastNode: the ending grid ID
    base::EntityId increment =
        0; // increment: the grid ID increment; 0 when blank (the range is the two points firstNode and lastNode)

    [[nodiscard]] bool operator==(const ContactBodyChangeRange&) const noexcept = default;
};

// One ContactBodyChange card: changes the definition of the deformable contact bodies in a load case (SOLs 101 and
// 400).
//
// Record: ContactBodyChange;id;kind;<ranges: bodyId;firstNode;lastNode;increment>
// needed. Node gives the grid points of a body that may come into contact; ModuleEntryExclusion removes the 2-node
// segments (2D) or the 4-node (or 3-node) patches (3D) whose corners are given, a patch by two ranges in sequence:
// (bodyId, -N1, lastNode, increment) then (bodyId, N3, N4, increment). The two types may not be mixed on one card.
struct ContactBodyChangeCard
{
    base::EntityId id = 0;     // the ContactSelection or ContactBodyChange ID of the load case; 0 is the load case 0
    std::string kind = "Node"; // Node or ModuleEntryExclusion
    std::vector<ContactBodyChangeRange> ranges;
};

} // namespace oor::model
