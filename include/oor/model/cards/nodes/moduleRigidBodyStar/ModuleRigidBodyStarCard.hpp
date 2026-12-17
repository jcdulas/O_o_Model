#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nodes/ModuleIds.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One ModuleRigidBodyStar card: a rigid body whose six independent degrees of freedom are those of one grid point and
// whose dependent degrees of freedom are components of any number of other grid points, all of which may lie in
// different modules (the multi-module counterpart of the RigidBodyStar, whose rules apply). A module is a
// [model;ModuleSection] section of the deck, a part of the deck; module 0 (a blank field) is the main Bulk Data.
//
// Record: ModuleRigidBodyStar;id;independentModuleId;independentNode;dependentComponents;
//     <dependents: dependentModule;dependentNode>
// The dependent points are pairs of a module and a grid point, one pair after the other from field 5 whatever the
// lines. alphaCoefficient and referenceTemperature come right after the last pair, in the next two fields, and each is
// optional (a blank alphaCoefficient with a referenceTemperature is allowed): the RigidBodyStar tells them from the
// points by being reals, and so does this card, the same way. Both are 0.0 when absent (the format gives
// referenceTemperature that default and leaves alphaCoefficient blank, as for the RigidBodyStar). The card belongs in
// the main Bulk Data (a rule of the deck, not of the card).
struct ModuleRigidBodyStarCard
{
    base::EntityId id = 0;
    base::EntityId independentModuleId = 0; // the module of independentNode, 0 for the main Bulk Data
    base::EntityId independentNode = 0;     // the grid point whose six degrees of freedom are the independent ones
    std::int32_t components =
        0; // dependentComponents: the digits of the dependent components, as one number in ascending order
    std::vector<ModuleId> dependents;  // (dependentModule<i>, dependentNode<i>), at least one
    double alphaCoefficient = 0.0;     // thermal expansion coefficient
    double referenceTemperature = 0.0; // reference temperature
};

} // namespace oor::model
