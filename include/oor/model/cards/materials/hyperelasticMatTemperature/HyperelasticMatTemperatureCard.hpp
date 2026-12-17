#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// The hyperelastic model of a HyperelasticMatTemperature card: the one of the HyperelasticMat it extends.
enum class HyperelasticMatTemperatureModel : std::uint8_t
{
    Mooney, // MooneyRivlin: the generalised Mooney-Rivlin model (the default)
    Ogden,  // Ogden
    Foam,   // Foam (laid out like Ogden)
    Aboyce, // ArrudaBoyce: Arruda-Boyce
    Gent    // Gent
};

// One HyperelasticMatTemperature card: the temperature dependence of the coefficients of a HyperelasticMat (a
// hyperelastic material of SOL 400). Each field holds the ID of a TableMaterial (0 when blank: the coefficient does not
// depend on the temperature) that gives the variation of the coefficient with the same place on the HyperelasticMat
// with the same id.
//
// Record: HyperelasticMatTemperature;id;modelName;bulkModulusTableId;densityTableId;thermalExpansionTableId;
//     structuralDampingTableId;coefficientC10TableIdOrCoefficientD1TableIdOrRubberModulusTableId;
//     coefficientC01TableIdOrCoefficientD2TableIdOrExponentOrModulusTableId;
//     coefficientD1TableIdOrCoefficientD3TableIdOrInvariantLimitTableId;coefficientD4TableIdOfOgden;
//     coefficientD5TableIdOfOgden;coefficientC20TableIdOrCoefficientD1TableId;
//     coefficientC11TableIdOrCoefficientD2TableId;coefficientC02TableIdOrCoefficientD3TableId;
//     coefficientD2TableIdOrCoefficientD4TableId;coefficientD5TableIdOfBoyce;coefficientC30TableId;
//     coefficientC21TableId;coefficientC12TableId;coefficientC03TableId;coefficientD3TableId;
//     coefficientC40TableIdOrCoefficientD1TableId;coefficientC31TableIdOrCoefficientD2TableId;
//     coefficientC22TableIdOrCoefficientD3TableId;coefficientC13TableIdOrCoefficientD4TableId;
//     coefficientC04TableIdOrCoefficientD5TableId;coefficientD4TableId;coefficientC50TableId;coefficientC41TableId;
//     coefficientC32TableId;coefficientC23TableId;coefficientC14TableId;coefficientC05TableId;coefficientD5TableId
// The model says what the fields whose name holds "Or" are; the fields after the last one it uses are left out. A
// common deck of Ogden or Foam puts the five tables of coefficientD<i> in fields 33 to 37; both places are read and the
// card is written in the place of the format.
//
// T(invariantLimit) is for Gent only. What a model does not use stays 0 and is not written: a card that gives a table
// the model has no field for is an error. The Mooney-Rivlin tables are kept in `coefficientCTableIds` in the order
// T(coefficientC10) T(coefficientC01) T(coefficientC20) T(coefficientC11) T(coefficientC02) T(coefficientC30)
// T(coefficientC21) T(coefficientC12) T(coefficientC03) T(coefficientC40) T(coefficientC31) T(coefficientC22)
// T(coefficientC13) T(coefficientC04) T(coefficientC50) T(coefficientC41) T(coefficientC32) T(coefficientC23)
// T(coefficientC14) T(coefficientC05).
struct HyperelasticMatTemperatureCard
{
    base::EntityId id = 0; // the HyperelasticMat that the card extends
    HyperelasticMatTemperatureModel modelName = HyperelasticMatTemperatureModel::Mooney;
    base::EntityId bulkModulusTableId = 0;
    base::EntityId densityTableId = 0;
    base::EntityId thermalExpansionTableId = 0;
    base::EntityId structuralDampingTableId = 0;
    std::array<base::EntityId, 20> coefficientCTableIds{}; // MooneyRivlin
    std::array<base::EntityId, 5>
        coefficientDTableIds{};              // T(D1) to T(D5): MooneyRivlin, Ogden, Foam, ArrudaBoyce and Gent
    base::EntityId rubberModulusTableId = 0; // ArrudaBoyce and Gent
    base::EntityId exponentOrModulusTableId = 0;
    base::EntityId invariantLimitTableId = 0; // Gent
};

} // namespace oor::model
