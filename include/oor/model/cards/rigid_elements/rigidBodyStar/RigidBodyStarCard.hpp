#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One RigidBodyStar card: a rigid body whose independent degrees of freedom are the six of one grid point and whose
// dependent degrees of freedom are some components of any number of other grid points.
//
// Record: RigidBodyStar;id;independentNode;dependentComponents;<dependentNodes: dependentNode>
// alphaCoefficient and referenceTemperature come right after the last dependentNode<i>, in the next two fields, and
// each of them is optional (a blank alphaCoefficient with a referenceTemperature is allowed). They are told from the
// grid points by being reals. Both are 0.0 when absent.
struct RigidBodyStarCard
{
    base::EntityId id = 0;
    base::EntityId independent = 0; // independentNode
    std::int32_t components = 0;    // dependentComponents: the digits of the dependent components, as one number
    std::vector<base::EntityId> dependents; // dependentNode<i>
    double alphaCoefficient = 0.0;          // thermal expansion coefficient
    double referenceTemperature = 0.0;      // reference temperature
};

} // namespace oor::model
