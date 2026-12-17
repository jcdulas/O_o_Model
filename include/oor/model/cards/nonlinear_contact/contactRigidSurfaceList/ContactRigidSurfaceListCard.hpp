#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One ContactRigidSurfaceList card: a list of rigid contact surfaces (ContactPatchSurface, ContactBezierSurface,
// ContactNurbsCurve or ContactNurbsSurface) that a ContactBodyWithParams names as a whole in its id (SOLs 101 and
// 400). Without it, a ContactBodyWithParams may name one of those surfaces directly.
//
// Record: ContactRigidSurfaceList;id;<rigidSurfaces: rigidSurfaceId>
struct ContactRigidSurfaceListCard
{
    base::EntityId id = 0;                // id: unique among the contact surfaces
    std::vector<base::EntityId> surfaces; // the rigidSurfaceIds of each rigid surface
};

} // namespace oor::model
