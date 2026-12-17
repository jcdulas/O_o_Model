#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One RigidBodyMulti card: a rigid body connected to any number of grid points, with its independent components given
// point by point.
//
// Record: RigidBodyMulti;id;<independents: independentNode;independentComponents>;<keyed sections>
//   DependentDofs;<dependents: dependentNode;dependentComponents>
// The independent pairs (independentNode<i>, independentComponents<i>) are at most six: three on the first line, from
// the second field, and three on the next, from the third field of that line. "dependentMarker" starts the dependent
// pairs (dependentNode<j>, dependentComponents<j>) and is the first field of a line: field 9 after one line of
// independent pairs, field 17 after two. The dependent pairs follow it, three to a line from the third field.
// alphaCoefficient and referenceTemperature are the two fields after the last dependent pair, each told from a point by
// being a real (0.0 when absent). Each independentComponents<i> and dependentComponents<j> holds the digits 1 to 6 of
// the components as one number. The rigid elements share the ID space of the elements.
struct RigidBodyMultiCard
{
    static constexpr std::size_t MAX_INDEPENDENT = 6;

    base::EntityId id = 0;
    std::vector<DofPair> independent; // independentNode<i>, independentComponents<i>
    std::vector<DofPair> dependent;   // dependentNode<j>, dependentComponents<j>
    double alphaCoefficient = 0.0;
    double referenceTemperature = 0.0;
};

} // namespace oor::model
