#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cmath>
#include <cstddef>
#include <limits>
#include <vector>

namespace oor::model
{

// One ShellConicalProp card: the property of the conical shell elements (ShellConical2).
//
// Record: ShellConicalProp;id;matId1;thickness1;matId2;inertia;matId3;thickness2;nonStructMass;fiberDistance1;
//     fiberDistance2;<phiAngles: phiAngle>
//
// matId1, matId2 and matId3 are the materials for membrane, bending and transverse shear behaviour; a blank one is 0
// and so is its blank thickness1, inertia or thickness2 (the format: a material and its thickness are both given or
// both zero or blank). fiberDistance1 and fiberDistance2, the fiber distances for stress recovery, have no default:
// they are NaN when blank. phiAngle1 to phiAngle14 (at most 14, in degrees) are the azimuthal coordinates of the stress
// recovery.
struct ShellConicalPropCard
{
    static constexpr double NO_VALUE = std::numeric_limits<double>::quiet_NaN();
    static constexpr std::size_t MAX_PHI = 14;

    base::EntityId id = 0;
    base::EntityId matId1 = 0;
    double thickness1 = 0.0; // membrane thickness
    base::EntityId matId2 = 0;
    double inertia = 0.0; // moment of inertia per unit width
    base::EntityId matId3 = 0;
    double thickness2 = 0.0; // transverse shear thickness
    double nonStructMass = 0.0;
    double fiberDistance1 = NO_VALUE;
    double fiberDistance2 = NO_VALUE;
    std::vector<double> phiAngle;
};

} // namespace oor::model
