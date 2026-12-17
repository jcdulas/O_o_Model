#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One GasketMatTemperature card: the temperature dependence of the properties of a GasketMat (a gasket of SOL 400).
// Each field holds the ID of a TableMaterial (0 when blank: the property does not depend on the temperature) that gives
// the variation of the property of the GasketMat with the same id.
//
// Record: GasketMatTemperature;id;membraneYoungsModulusTableId;membranePoissonRatioTableId;membraneDensityTableId;
//     loadingTableId;unloadingTableId1;unloadingTableId2;unloadingTableId3;unloadingTableId4;unloadingTableId5;
//     unloadingTableId6;unloadingTableId7;unloadingTableId8;unloadingTableId9;unloadingTableId10;
//     yieldPressureTableId;tensileModulusTableId;transverseShearModulusTableId;initialGapTableId
// membraneYoungsModulusTableId, membranePoissonRatioTableId and membraneDensityTableId are the Young's modulus,
// Poisson's ratio and mass density of the membrane, loadingTableId the loading curve and unloadingTableId1 to
// unloadingTableId10 the unloading curves, yieldPressureTableId, tensileModulusTableId, transverseShearModulusTableId
// and initialGapTableId the yield pressure, tensile modulus, transverse shear modulus and initial gap of the
// out-of-plane behaviour.
struct GasketMatTemperatureCard
{
    static constexpr std::size_t UNLOADING_TABLES = 10;

    base::EntityId id = 0; // the GasketMat that the card extends
    base::EntityId membraneYoungsModulusTableId = 0;
    base::EntityId membranePoissonRatioTableId = 0;
    base::EntityId membraneDensityTableId = 0;
    base::EntityId loadingTableId = 0;
    std::array<base::EntityId, UNLOADING_TABLES> unloadingTableIds{};
    base::EntityId yieldPressureTableId = 0;
    base::EntityId tensileModulusTableId = 0;
    base::EntityId transverseShearModulusTableId = 0;
    base::EntityId initialGapTableId = 0;
};

} // namespace oor::model
