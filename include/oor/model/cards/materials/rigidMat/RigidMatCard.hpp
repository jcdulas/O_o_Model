#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <optional>

namespace oor::model
{

// One RigidMat card: a rigid material of SOL 700 (a rigid body is the elements whose properties name it).
//
// Record: RigidMat;id;density;youngsModulus;poissonRatio;mass;centerX;centerY;centerZ;inertiaXx;inertiaXy;inertiaXz;
//     inertiaYy;inertiaYz;inertiaZz;frameId;velocityX;velocityY;velocityZ;angularVelocityX;angularVelocityY;
//     angularVelocityZ;localCenterX;localCenterY;localCenterZ
// The continuation lines may be left out. A blank mass, centre of gravity or inertia is computed from the density and
// the mesh of the body, and a blank velocity is taken from the initial conditions of the grid points of the body (a
// blank field is not 0.0 for these), so they are kept as optional values. The centre of gravity is given in the basic
// system (centerX, centerY, centerZ) or in the system frameId (localCenterX, localCenterY, localCenterZ), not both.
struct RigidMatCard
{
    base::EntityId id = 0;
    double density = 1.0;
    double youngsModulus = 1.0;
    double poissonRatio = 0.2;
    std::optional<double> mass;
    std::array<std::optional<double>, 3> center{};  // centerX, centerY, centerZ
    std::array<std::optional<double>, 6> inertia{}; // inertiaXx, inertiaXy, inertiaXz, inertiaYy, inertiaYz, inertiaZz
    base::EntityId frameId = 0;                         // the system of the inertia and of the local centre; 0 is blank
    std::array<std::optional<double>, 3>
        velocity{}; // velocityX, velocityY, velocityZ: the initial translational velocity
    std::array<std::optional<double>, 3>
        rotation{}; // angularVelocityX, angularVelocityY, angularVelocityZ: the initial rotational velocity
    std::array<std::optional<double>, 3> localCenter{}; // localCenterX, localCenterY, localCenterZ
};

} // namespace oor::model
