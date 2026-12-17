#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One ContactBezierSurface card: a rigid contact body made of a Bezier surface (SOLs 101 and 400). A
// ContactRigidSurfaceList or a ContactBodyWithParams names it by its id.
//
// Record: ContactBezierSurface;id;pointCount1;pointCount2;subdivisions1;subdivisions2;<nodes: node>
// The pointCount1 x pointCount2 control points are given pointCount1 for the first value of the second direction, then
// pointCount1 for the second, and so on. For a mesh of 2 x 2 the normal order is 1,2,3,4 and the reversed order 2,1,4,3
// (it turns the interior side).
struct ContactBezierSurfaceCard
{
    base::EntityId id = 0;             // id: unique among the contact surfaces
    std::int32_t pointCount1 = 0;      // the points in the first direction
    std::int32_t pointCount2 = 0;      // the points in the second direction
    std::int32_t subdivisions1 = 0;    // the subdivisions in the first direction
    std::int32_t subdivisions2 = 0;    // the subdivisions in the second direction
    std::vector<base::EntityId> nodes; // pointCount1 x pointCount2 grid points
};

} // namespace oor::model
