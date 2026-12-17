#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// The force deflection curve rule forceDeflectionRule of a BushingPropFreq or FastenerPropFreq: a dependence between
// displacement components.
enum class ForceDeflectionRule : std::uint8_t
{
    None, // blank or NonlinearResponse: the six directions are independent
    Trxy, // radial dependence between the x and y displacements
    Trxz,
    Tryz,
    Ts // spherical dependence between x, y and z
};

// The fuseOption field: the failure mode that the fuse uses.
enum class FuseOption : std::uint8_t
{
    RelativeDisplacement, // RelativeDisplacement (the default)
    UltimateLoad,         // UltimateLoad
    ActualUltimateLoad    // ActualUltimateLoad
};

// One BushingPropFreq card: the frequency dependent or nonlinear properties of the BushingProp with the same ID.
//
// Record: BushingPropFreq;id;<keyed sections>
//   Stiffness;stiffnessTableId1;stiffnessTableId2;stiffnessTableId3;stiffnessTableId4;stiffnessTableId5;
//     stiffnessTableId6
//   Damping;dampingTableId1;dampingTableId2;dampingTableId3;dampingTableId4;dampingTableId5;dampingTableId6
//   StructuralDamping;structuralDampingTableId1;structuralDampingTableId2;structuralDampingTableId3;
//     structuralDampingTableId4;structuralDampingTableId5;structuralDampingTableId6
//   NonlinearForce;nonlinearForceTableId1;nonlinearForceTableId2;nonlinearForceTableId3;nonlinearForceTableId4;
//     nonlinearForceTableId5;nonlinearForceTableId6
//   (blank key);forceDeflectionRule;fuseMode;direction;fuseOption;lowerBound;upperBound;fuseStiffnessRetention;
//     largeRotationEndA
//
// The ID is the one of the BushingProp it extends (the card has an ID space of its own: one BushingPropFreq per
// BushingProp). The tables are TableDynamic entries, 0 when blank. when only structuralDampingTableId1 is given,
// structuralDampingTableId2 to structuralDampingTableId6 blank, the one damping table is the one of all six directions;
// the card stores that resolved (all six), and a structuralDampingTableId2 to structuralDampingTableId6 given (a 0 too)
// makes the six independent. A group with only zeros is the same as a group that is left out. The fuse lines follow the
// last group line (their first field is in field 3 of the line, the flag field is blank).
struct BushingPropFreqCard
{
    static constexpr double DEFAULT_FUSE_STIFFNESS_RETENTION = 1.0e-5;

    base::EntityId id = 0;
    std::array<base::EntityId, 6> stiffnessTableIds = {}; // stiffnessTableId1 .. stiffnessTableId6
    std::array<base::EntityId, 6> dampingTableIds = {};   // dampingTableId1 .. dampingTableId6
    std::array<base::EntityId, 6> structuralDampingTableIds =
        {};                                                    // structuralDampingTableId1 .. structuralDampingTableId6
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
