#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One Beam3 card: a three-node beam element (ends A and B and a middle point C).
//
// Record: Beam3;id;propId;nodeA;nodeB;nodeC;orientationNode;orientation1;orientation2;orientation3;offset1A;offset2A;
//     offset3A;offset1B;offset2B;offset3B;offset1C;offset2C;offset3C;twistA;twistB;twistC;warpingPointA;
//     warpingPointB;warpingPointC
//
// Field 6 is an integer (orientationNode) or a real (orientation1): `orientationNode` and `orientation` are the two
// forms; the orientation is required, so exactly one of `orientationNode` and a non-zero `orientation` is given (a
// vector of length 0 means none; orientationNode cannot be nodeA, nodeB or nodeC). nodeC, warpingPointA, warpingPointB
// and warpingPointC may be blank (0: without nodeC the element is a two-node beam). warpingPointA, warpingPointB and
// warpingPointC are the grid or scalar points of the warping degrees of freedom at the three nodes.
struct Beam3Card
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;
    base::EntityId nodeC = 0; // 0: blank

    base::EntityId orientationNode = 0;     // the grid point that gives the orientation vector; 0: none
    std::array<double, 3> orientation =
        {}; // orientation1 orientation2 orientation3: the orientation vector; all zero: none

    std::array<double, 3> offsetA =
        {}; // offset1A offset2A offset3A: offset vector at end A, in the displacement system of nodeA
    std::array<double, 3> offsetB = {}; // offset1B offset2B offset3B: offset vector at end B
    std::array<double, 3> offsetC = {}; // offset1C offset2C offset3C: offset vector at the middle point
    std::array<double, 3> twist = {};   // twistA twistB twistC: pretwist angles in degrees at A, B and C
    base::EntityId warpingPointA = 0;   // 0: blank
    base::EntityId warpingPointB = 0;
    base::EntityId warpingPointC = 0;

    [[nodiscard]] bool hasVector() const noexcept
    {
        return orientation[0] != 0.0 || orientation[1] != 0.0 || orientation[2] != 0.0;
    }
};

} // namespace oor::model
