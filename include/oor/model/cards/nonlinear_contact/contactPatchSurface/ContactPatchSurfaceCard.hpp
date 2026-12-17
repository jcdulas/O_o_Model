#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <vector>

namespace oor::model
{

// One quadrilateral patch of a rigid contact body: its number and its four grid points. The right-hand rule on the
// order of the points gives the interior side of the rigid surface.
struct ContactPatch
{
    base::EntityId patchId = 0;            // the patch number, from 1 up
    std::array<base::EntityId, 4> grids{}; // node1 to node4

    [[nodiscard]] bool operator==(const ContactPatch&) const noexcept = default;
};

// One ContactPatchSurface card: a rigid contact body made of quadrilateral patches (SOLs 101 and 400). A
// ContactRigidSurfaceList or a ContactBodyWithParams names it by its id.
//
// Record: ContactPatchSurface;id;<patches: patchId;node1;node2;node3;node4>
struct ContactPatchSurfaceCard
{
    base::EntityId id = 0; // id: unique among the contact surfaces
    std::vector<ContactPatch> patches;
};

} // namespace oor::model
