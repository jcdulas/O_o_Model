#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <optional>

namespace oor::model
{

// One ElastoPlasticMatTemperature card: the temperature dependence of the properties of an ElastoPlasticMat (the
// thermo-elasto-plastic material of SOL 400). Each field holds the ID of a table (0 when blank: the property does not
// depend on the temperature); the value of the ElastoPlasticMat with the same id is replaced or modified by the table.
//
// Record: ElastoPlasticMatTemperature;id;yieldStressTableId;stressStrainCurvesTableId;hardeningSlopeTableId;
//     <keyed sections>
//   ChabocheHardening;chabocheYieldStressTableId;saturatedIsotropicHardeningTableId;isotropicHardeningRateTableId;
//     kinematicHardeningModulusTableId;kinematicRecallRateTableId;viscousCoefficientTableId;viscousExponentTableId;
//     memoryHardeningLimitTableId;memoryHardeningCoefficientTableId;memoryEvolutionFactorTableId
// temperatures(Y0), temperatures(H) and the constants of the chabocheHardening group are TableMaterial IDs and
// temperatures(FID) is a TableStressTemperature ID. temperatures(FID) replaces temperatures(Y0) and temperatures(H)
// (SOL 400 blanks them when temperatures(FID) is given). The chabocheHardening group is written on the line that starts
// at field 17, as the format draws it.
struct ElastoPlasticMatTemperatureCard
{
    static constexpr std::size_t CHABOCHE_TABLES = 10;

    base::EntityId id = 0; // the ElastoPlasticMat that the card extends
    base::EntityId yieldStressTableId = 0;
    base::EntityId stressStrainCurvesTableId = 0;
    base::EntityId hardeningSlopeTableId = 0;
    std::optional<std::array<base::EntityId, CHABOCHE_TABLES>>
        chabocheHardening; // chabocheYieldStressTableId, saturatedIsotropicHardeningTableId,
                           // isotropicHardeningRateTableId, kinematicHardeningModulusTableId,
                           // kinematicRecallRateTableId, viscousCoefficientTableId, viscousExponentTableId,
                           // memoryHardeningLimitTableId, memoryHardeningCoefficientTableId,
                           // memoryEvolutionFactorTableId
};

} // namespace oor::model
