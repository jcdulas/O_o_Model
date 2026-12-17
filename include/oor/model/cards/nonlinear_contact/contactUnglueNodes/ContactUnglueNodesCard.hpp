#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <vector>

namespace oor::model
{

// One ContactUnglueNodes card (SOLs 101 and 400): the grid points of a contact body that are taken out of glued contact
// and use standard contact instead (for a crack, the points along it).
//
// Record: ContactUnglueNodes;id;bodyId;<nodes: node>
// ID is selected by a SubcaseStart or a step with the Case Control command ContactSelection=ID or ContactUnglueNodes=ID
// (the ContactUnglueNodes command wins over ContactSelection for an entry with the same ID); an ID of 0 puts the entry
// in load case 0, which needs no command and always acts, so 0 is a valid ID. The entry may be repeated for every
// subcase and body, so several cards share an ID (IdSpace::Group, category Other: no new kind of ID). bodyId is the
// body, a ContactBody or a ContactBodyWithParams (`ContactBody`). The grid points are a list of IDs, "a Through b"
// ranges and "a Through b By n" ranges; the increment must be a positive integer, so a range goes up (the format wants
// a positive increment), and a range with no By has the increment 1. A single point is a `Node`, the ends of a range
// are `NodeInRange` (a range may skip points that no Node defines).
struct ContactUnglueNodesCard
{
    base::EntityId id = 0;
    base::EntityId bodyId = 0;
    std::vector<ContactRun> grids;

    [[nodiscard]] bool operator==(const ContactUnglueNodesCard&) const noexcept = default;
};

} // namespace oor::model
