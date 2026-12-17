#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactNurbs.hpp"

#include <cstdint>

namespace oor::model
{

// One ContactNurbsCurve card: a 2D rigid contact body made of a NURBS curve (SOLs 101 and 400). A
// ContactRigidSurfaceList or a ContactBodyWithParams names it by its id.
//
// Record: ContactNurbsCurve;id;pointCountU;orderU;subdivisions;<keyed sections>
//   Node;<controlNodes: nodeId>
//   Coordinates;<coordinates: coordinate>
//   HomogeneousCoordinates;<weights: homogeneous>
//   KnotVector;<knots: knot>
// each list on lines of its own. pointCountU is negative when the control points are given by coordinates; there are
// |pointCountU| control points (two coordinates each), one homogeneous coordinate each, and |pointCountU| + orderU
// knots.
struct ContactNurbsCurveCard
{
    base::EntityId id = 0;         // id: unique among the contact surfaces
    std::int32_t pointCountU = 0;  // the control points (negative: given by coordinates)
    std::int32_t orderU = 0;       // the order
    std::int32_t subdivisions = 0; // the subdivisions
    ContactNurbsData data;         // Nodes or coordinates, homogeneous, knots
};

} // namespace oor::model
