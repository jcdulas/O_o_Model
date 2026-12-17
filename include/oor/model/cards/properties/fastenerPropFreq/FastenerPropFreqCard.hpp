#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/bushingPropFreq/BushingPropFreqCard.hpp"

#include <array>

namespace oor::model
{

// One FastenerPropFreq card: the frequency dependent and nonlinear properties of the FastenerProp with the same ID.
//
// Record: FastenerPropFreq;id;<keyed sections>
//   Stiffness;stiffnessTableId1;stiffnessTableId2;stiffnessTableId3;stiffnessTableId4;stiffnessTableId5;
//     stiffnessTableId6
//   StructuralDamping;structuralDampingTableId
//   NonlinearForce;nonlinearForceTableId1;nonlinearForceTableId2;nonlinearForceTableId3;nonlinearForceTableId4;
//     nonlinearForceTableId5;nonlinearForceTableId6
//   (blank key);forceDeflectionRule;fuseMode;direction;fuseOption;lowerBound;upperBound;fuseStiffnessRetention;
//     largeRotationEndA
//
// The ID is the one of the FastenerProp it extends (the card has an ID space of its own: one FastenerPropFreq per
// FastenerProp). The tables are TableDynamic entries, 0 when blank. A group with only zeros is the same as a group that
// is left out.
struct FastenerPropFreqCard
{
    static constexpr double DEFAULT_FUSE_STIFFNESS_RETENTION = 1.0e-5;

    base::EntityId id = 0;
    std::array<base::EntityId, 6> stiffnessTableIds = {};      // stiffnessTableId1 .. stiffnessTableId6
    base::EntityId structuralDampingTableId = 0;               // structuralDampingTableId
    std::array<base::EntityId, 6> nonlinearForceTableIds = {}; // nonlinearForceTableId1 .. nonlinearForceTableId6
    ForceDeflectionRule forceDeflectionRule = ForceDeflectionRule::None;
    int fuseMode =
        0; // 0: always active, 1: deactivated at failure (kept for post processing), 2: deactivated and removed
    int direction = 0; // the fuse directions: digits 1 to 6, 0 for any
    FuseOption fuseOption = FuseOption::RelativeDisplacement;
    double lowerBound = 0.0;                                          // lower failure bound
    double upperBound = 0.0;                                          // upper failure bound
    double fuseStiffnessRetention = DEFAULT_FUSE_STIFFNESS_RETENTION; // fuse stiffness retention factor
    int largeRotationEndA = 0;                                        // large rotation at end A
};

} // namespace oor::model
