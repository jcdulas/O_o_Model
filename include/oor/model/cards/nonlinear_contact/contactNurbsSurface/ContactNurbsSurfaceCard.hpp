#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactNurbs.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One ContactNurbsSurface card: a rigid contact body made of a NURBS surface (SOLs 101 and 400). A
// ContactRigidSurfaceList or a ContactBodyWithParams names it by its id.
//
// Record: ContactNurbsSurface;id;pointCountU;pointCountV;orderU;orderV;subdivisionsU;subdivisionsV;<keyed sections>
//   Node;<controlNodes: nodeId>
//   Coordinates;<coordinates: coordinate>
//   HomogeneousCoordinates;<weights: homogeneous>
//   KnotVector;<knots: knot>
//   Trimming;<trimCurves: trimCurveId>
// each list on lines of its own. pointCountU is negative when the control points are given by coordinates; there are
// |pointCountU| x pointCountV control points, one homogeneous coordinate each, and (|pointCountU| + orderU) +
// (pointCountV + orderV) knots.
struct ContactNurbsSurfaceCard
{
    base::EntityId id = 0;                    // id: unique among the contact surfaces
    std::int32_t pointCountU = 0;             // the control points in the U direction (negative: given by coordinates)
    std::int32_t pointCountV = 0;             // the control points in the V direction
    std::int32_t orderU = 0;                  // the order along U
    std::int32_t orderV = 0;                  // the order along V
    std::int32_t subdivisionsU = 0;           // the subdivisions along U
    std::int32_t subdivisionsV = 0;           // the subdivisions along V
    ContactNurbsData data;                    // Nodes or coordinates, homogeneous, knots
    std::vector<base::EntityId> trimCurveIds; // the ContactTrimCurve trimming curves, in the AeroTrim list
};

} // namespace oor::model
