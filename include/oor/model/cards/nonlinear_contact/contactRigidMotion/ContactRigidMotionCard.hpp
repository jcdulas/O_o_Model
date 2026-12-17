#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactMotion.hpp"

#include <cstdint>
#include <optional>

namespace oor::model
{

// One ContactRigidMotion card: the motion of a rigid contact body (SOLs 101 and 400). A ContactBodyWithParams or a
// ContactFaceRegion names it by its id.
//
// Record:
//   ContactRigidMotion;id;referenceNode;control;<keyed sections>
//     ApproachVelocity;approachAngularVelocity;approachAxis1;approachAxis2;approachAxis3;approachVelocity1;
//     approachVelocity2;approachVelocity3
//     Growth;growthFactor1;growthFactor2;growthFactor3;growthTable1;growthTable2;growthTable3
//   ContactRigidMotion;id;referenceNode;control;loadNode;angularVelocity;axisCosine1;axisCosine2;axisCosine3;
//     rigidVelocity1;rigidVelocity2;rigidVelocity3;<keyed sections>
//     ApproachVelocity;approachAngularVelocity;approachAxis1;approachAxis2;approachAxis3;approachVelocity1;
//     approachVelocity2;approachVelocity3
//     Growth;growthFactor1;growthFactor2;growthFactor3;growthTable1;growthTable2;growthTable3
// All the continuation lines may be left out.
struct ContactRigidMotionCard
{
    base::EntityId id = 0;            // id: unique among the ContactRigidMotion cards
    base::EntityId referenceNode = 0; // the grid point of the reference point of the body (0: the basic system)
    std::int32_t control = 0;         // -1 position control, 0 velocity control, a grid point number for load control
    ContactMotion motion;             // the loadNode ... rigidVelocity3 line
    std::optional<ContactApproach> approach; // the ApproachVelocity line
    std::optional<ContactGrowth> growth;     // the Growth line
};

} // namespace oor::model
