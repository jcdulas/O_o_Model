#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One GasketMat card: a gasket material of SOL 400, nonlinear in the thickness direction and for compression only (the
// membrane behaviour is the one of the IsoMat named in membraneMatId).
//
// Record: GasketMat;id;membraneMatId;behaviorKind;loadingTableId;unloadingTableId1;unloadingTableId2;
//     unloadingTableId3;unloadingTableId4;unloadingTableId5;unloadingTableId6;unloadingTableId7;unloadingTableId8;
//     unloadingTableId9;unloadingTableId10;yieldPressure;tensileModulus;transverseShearModulus;initialGap;
//     yieldPressureTableId;tensileModulusTableId;transverseShearModulusTableId;initialGapTableId
// loadingTableId is the loading path and unloadingTableId1 to unloadingTableId10 the unloading paths, TableStress
// tables of pressure against closure (the unloading paths may be left out when the gasket does not unload).
// yieldPressure, tensileModulus and transverseShearModulus are required.
struct GasketMatCard
{
    static constexpr std::size_t UNLOADING_TABLES = 10;

    base::EntityId id = 0;             // the gasket material ID (the material ID space)
    base::EntityId membraneMatId = 0;  // the IsoMat of the membrane behaviour
    std::int32_t behaviorKind = 0;     // 0: the only type there is
    base::EntityId loadingTableId = 0; // the TableStress of the loading path
    std::array<base::EntityId, UNLOADING_TABLES>
        unloadingTableIds{};                          // the TableStress of each unloading path (0 when blank)
    double yieldPressure = 0.0;                       // the yield pressure
    double tensileModulus = 0.0;                      // the tensile modulus (pressure per unit length)
    double transverseShearModulus = 0.0;              // the transverse shear modulus
    double initialGap = 0.0;                          // the initial gap
    // TableStress of the yield pressure (not used yet by the program)
    base::EntityId yieldPressureTableId = 0;
    base::EntityId tensileModulusTableId = 0;         // TableStress of the tensile modulus (not used yet)
    base::EntityId transverseShearModulusTableId = 0; // TableStress of the transverse shear modulus (not used yet)
    base::EntityId initialGapTableId = 0;             // TableStress of the initial gap (not used yet)
};

} // namespace oor::model
