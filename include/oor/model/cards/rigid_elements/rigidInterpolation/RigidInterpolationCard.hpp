#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// A weighted group of a RigidInterpolation card: components<i> of the grid points node<i>,j count with the
// weight<i>.
struct RigidInterpolationGroup
{
    double weight = 0.0;               // weight<i>
    std::int32_t components = 0;       // components<i>: the digits of the components, as one number
    std::vector<base::EntityId> nodes; // node<i>,1 node<i>,2 ...

    [[nodiscard]] bool operator==(const RigidInterpolationGroup&) const noexcept = default;
};

// A dependent degree of freedom of a RigidInterpolation card listed after "dependentMarker": components
// dependentComponents<i> of grid point dependentNode<i>.
struct RigidInterpolationDependent
{
    base::EntityId node = 0;     // dependentNode<i>
    std::int32_t components = 0; // dependentComponents<i>

    [[nodiscard]] bool operator==(const RigidInterpolationDependent&) const noexcept = default;
};

// One RigidInterpolation card: the motion of a reference grid point is the weighted average of the motion of other grid
// points.
//
// Record: RigidInterpolation;id;referenceNode;referenceComponents;<terms: weight;components;<nodes: node>>;
//     <keyed sections>
//   DependentDofs;<dependents: dependentNode;dependentComponents>
//   ThermalExpansion;alphaCoefficient;referenceTemperature
// The groups (weight<i>, components<i>, node<i>,j...) follow each other from field 5 on with no padding: a group ends
// where the next real (the next weight) or a keyword starts. "dependentMarker" and "alphaCoefficient" each begin a
// line, and both parts are optional. Without "dependentMarker" only the referenceComponents components of the reference
// point are dependent. alphaCoefficient and referenceTemperature are 0.0 when absent. Reading skips blank fields;
// writing packs the fields, so a card comes back as written by the library.
struct RigidInterpolationCard
{
    base::EntityId id = 0;
    base::EntityId referenceNode = 0; // referenceNode
    std::int32_t refComponents = 0;   // referenceComponents
    std::vector<RigidInterpolationGroup> groups;
    std::vector<RigidInterpolationDependent>
        dependents; // the dependentMarker list; empty when there is no "dependentMarker"
    double alphaCoefficient = 0.0;
    double referenceTemperature = 0.0;
};

} // namespace oor::model
