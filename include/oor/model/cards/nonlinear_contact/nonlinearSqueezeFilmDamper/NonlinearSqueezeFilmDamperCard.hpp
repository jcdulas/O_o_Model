#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string>

namespace oor::model
{

// One NonlinearSqueezeFilmDamper card: a nonlinear transient radial squeeze film damper between two coincident grid
// points (a nonlinear load, selected with NonlinearLoadSelection = setId, like the nonlinear load cards).
//
// Record: NonlinearSqueezeFilmDamper;setId;nodeA;nodeB;plane;bearingDiameter;bearingLength;bearingClearance;
//     bearingKind;viscosity;vapourPressure;portCount;pressure1;portAngle1;pressure2;portAngle2;pointCount;offset1;
//     offset2;serviceGroup;serviceEvaluation;serviceParameter1;serviceParameter2;serviceParameter3;serviceParameter4;
//     serviceParameter5;serviceParameter6;serviceParameter7;serviceParameter8
// With serviceGroup the damper takes its characteristics from an external service (ServiceConnection) and the
// fields from bearingDiameter to offset2 are ignored: they may be blank, and are then 0.0 in the card. Without it,
// bearingDiameter, bearingLength, bearingClearance, viscosity, vapourPressure and portCount are required, and so are
// pressure1 and portAngle1 with one or two ports and pressure2 and portAngle2 with two.
struct NonlinearSqueezeFilmDamperCard
{
    base::EntityId setId = 0; // the nonlinear load set (several cards may share it)
    base::EntityId nodeA = 0; // the inner grid point (the journal)
    base::EntityId nodeB = 0; // the outer grid point (the housing)
    std::string plane = "PlaneXy"; // PlaneXy, PlaneYz or PlaneZx (the format also writes PlaneXz), in the displacement
                                   // systems of nodeA and nodeB
    double bearingDiameter = 0.0;     // the journal diameter
    double bearingLength = 0.0;       // the damper length
    double bearingClearance = 0.0;    // the radial clearance
    std::string bearingKind = "Long"; // Long or Short bearing
    double viscosity = 0.0;           // the dynamic viscosity of the lubricant
    double vapourPressure = 0.0;      // the vapour pressure of the lubricant
    std::int32_t portCount = 0;       // the number of lubrication ports: 1 or 2
    double pressure1 = 0.0;           // the boundary pressure of port 1
    double portAngle1 = 0.0;          // the angular position of port 1
    double pressure2 = 0.0;           // the boundary pressure of port 2
    double portAngle2 = 0.0;          // the angular position of port 2
    std::int32_t pointCount = 101;    // the number of finite difference points of the damper arc (odd, below 201)
    double offset1 = 0.0;             // the offset in the direction 1
    double offset2 = 0.0;             // the offset in the direction 2
    std::string serviceGroup; // the group name of the ServiceConnection statement; blank without an external service
    std::string serviceEvaluation; // the "evalname" argument passed to the service
    std::array<double, 8> serviceParameters{}; // the parameters "parm1" to "parm8" passed to the service
};

} // namespace oor::model
