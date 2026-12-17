#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One CylindricalFrameByPoints card: a cylindrical coordinate system defined by three points.
//
// Record: CylindricalFrameByPoints;id;referenceFrameId;pointA1;pointA2;pointA3;pointB1;pointB2;pointB3;pointC1;
//     pointC2;pointC3
//
// The points are given in the system referenceFrameId (0 or blank: the basic system). pointA is the origin, pointB a
// point on the z-axis and pointC a point in the plane of the azimuthal origin. The card holds what was written: the
// axes are not computed here, and the three points are not checked for being distinct and noncolinear (the format
// leaves that to the geometry processor).
struct CylindricalFrameByPointsCard
{
    base::EntityId id = 0;
    base::EntityId referenceFrameId = 0;
    std::array<double, 3> pointA = {};
    std::array<double, 3> pointB = {};
    std::array<double, 3> pointC = {};
};

} // namespace oor::model
