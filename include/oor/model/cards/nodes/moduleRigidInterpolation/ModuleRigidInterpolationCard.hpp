#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nodes/ModuleIds.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// A weighted group of a ModuleRigidInterpolation card: the components<i> of the grid points node<i>,j (each
// in the module moduleId<i>,j) count with the weight<i>.
struct ModuleRigidInterpolationGroup
{
    double weight = 0.0;          // weight<i>
    std::int32_t components = 0;  // components<i>: the digits of the components, as one number in ascending order
    std::vector<ModuleId> points; // (moduleId<i>,j, node<i>,j), at least one

    [[nodiscard]] bool operator==(const ModuleRigidInterpolationGroup&) const noexcept = default;
};

// A dependent degree of freedom listed after "dependentList": the components dependentComponents<k> of the grid point
// dependentNode<k>, which is in the module moduleId<k>.
struct ModuleRigidInterpolationDependent
{
    ModuleId point;              // (moduleId<k>, dependentNode<k>)
    std::int32_t components = 0; // dependentComponents<k>

    [[nodiscard]] bool operator==(const ModuleRigidInterpolationDependent&) const noexcept = default;
};

// One ModuleRigidInterpolation card: the motion of a reference grid point is the weighted average of the motion of
// other grid points, all of which may lie in different modules (the multi-module counterpart of the RigidInterpolation,
// whose rules apply). A module is a [model;ModuleSection] section of the deck, a part of the deck; module 0 (a blank
// field) is the main Bulk Data.
//
// Record: ModuleRigidInterpolation;id;referenceModuleId;referenceNode;referenceComponents;
//     <weightedGroups: weightedGroupItem>;<keyed sections>
//   DependentDofs;<dependents: dependentModuleId;dependentNode;dependentComponents>
//   ThermalExpansion;alphaCoefficient;referenceTemperature
// The groups follow each other from field 5 with no padding: a group is weight<i>, components<i> and the pairs of a
// module and a grid point up to the next real (the next weight<i>) or a keyword, whatever the lines (the "-etc." cells
// of the format stand for the pairs that follow). "dependentList" and "alphaCoefficient" each begin a line, as the
// RigidInterpolation writes them, and both parts are optional. The dependentList part has two triples of a module, a
// grid point and components on each line: the keyword (on its first line) or a blank takes the first field, the triples
// the fields 2 to 4 and 5 to 7, and the last field is blank. Without "dependentList" only the referenceComponents
// components of the reference point are dependent. alphaCoefficient and referenceTemperature are 0.0 when absent.
// Reading skips blank fields between the groups; writing packs the fields and writes every module (a blank module in
// the middle of a group would read as padding), so a card comes back as the library writes it. The card belongs in the
// main Bulk Data (a rule of the deck, not of the card).
struct ModuleRigidInterpolationCard
{
    base::EntityId id = 0;
    base::EntityId referenceModuleId = 0;                      // the module of referenceNode, 0 for the main Bulk Data
    base::EntityId referenceNode = 0;                          // referenceNode
    std::int32_t referenceComponents = 0;                      // referenceComponents
    std::vector<ModuleRigidInterpolationGroup> groups;         // at least one
    std::vector<ModuleRigidInterpolationDependent>
        dependents; // the dependentList list; empty when there is no "dependentList"
    double alphaCoefficient = 0.0;
    double referenceTemperature = 0.0;
};

} // namespace oor::model
