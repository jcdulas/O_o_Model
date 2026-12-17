#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One CurvedBeam2 card: a curved beam, curved pipe or elbow element between two grid points.
//
// Record: CurvedBeam2;id;propId;nodeA;nodeB;orientationNode;orientation1;orientation2;orientation3;geometryOption
//
// Field 5 is an integer (orientationNode) or a real (orientation1): `orientationNode` and `orientation` are the two
// forms. The orientation is required: a vector of length 0 means none, so exactly one of `orientationNode` and a
// non-zero `orientation` is given. geometryOption (1 to 4) tells how the bend is defined (centre of curvature, a
// tangent point, ...); it has no default.
struct CurvedBeam2Card
{
    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;

    base::EntityId orientationNode = 0;     // the grid point that gives the orientation vector; 0: none
    std::array<double, 3> orientation =
        {}; // orientation1 orientation2 orientation3: the orientation vector; all zero: none

    std::int32_t geometryOption = 1; // 1 to 4

    [[nodiscard]] bool hasVector() const noexcept
    {
        return orientation[0] != 0.0 || orientation[1] != 0.0 || orientation[2] != 0.0;
    }
};

} // namespace oor::model
