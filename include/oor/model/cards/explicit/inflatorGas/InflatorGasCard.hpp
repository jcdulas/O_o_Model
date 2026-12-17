#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// constantKind (field 2): what constantValue is, the specific gas constant of the gas or its molar weight. A blank
// constantKind is ResponseSpectrum. With the molar weight the model needs the universal gas constant, Parameter
// UniversalGasConstant (a rule of the model, not of the card).
enum class InflatorGasConstant : std::uint8_t
{
    SpecificGasConstant,
    MolarWeight
};
inline constexpr std::array<std::string_view, 2> INFLATOR_GAS_CONSTANT_WORDS{"ResponseSpectrum", "MolecularWeight"};

// heatLaw (field 4): how the specific heat at constant pressure varies: it is a constant, it follows a TableDynamic of
// the temperature, or it is a polynomial of the temperature. A blank heatLaw is Constant.
enum class InflatorGasHeatLaw : std::uint8_t
{
    Constant,
    Table,
    Polynomial
};
inline constexpr std::array<std::string_view, 3> INFLATOR_GAS_HEAT_LAW_WORDS{"Constant", "Table", "Polynomial"};

// One InflatorGas card (SOL 700): a thermally ideal gas that a StandardInflator, HybridInflator or
// InitialGasComposition names (ColdGasInflator and StandardInflator name it in their id field).
//
// Record: InflatorGas;id;constantKind;constantValue;heatLaw;heatCoefficient1;heatCoefficient2;heatCoefficient3;
//     heatCoefficient4
// (the common decks breaks the word Constant in two over fields 4 and 5; it is the word in field 4 and heatCoefficient1
// in 5.) id numbers the card, an integer although the format names it. constantValue is the number that constantKind
// says, greater than zero and required. heatCoefficient1 depends on heatLaw: the constant specific heat (Constant), the
// number of a TableDynamic (Table) or the first coefficient of the polynomial (Polynomial); it is required and greater
// than zero. heatCoefficient2, heatCoefficient3 and heatCoefficient4 are the other coefficients of the polynomial, 0.0
// when blank, and belong to Polynomial only. The card keeps heatCoefficient1 in `v1` or `table` according to heatLaw
// and ignores the other one.
struct InflatorGasCard
{
    base::EntityId id = 0; // unique number of the gas
    InflatorGasConstant type = InflatorGasConstant::SpecificGasConstant;
    double constantValue = 0.0; // the gas constant or the molar weight, greater than zero
    InflatorGasHeatLaw heatLaw = InflatorGasHeatLaw::Constant;
    double heatCoefficient1 = 0.0;  // Constant: the specific heat; Polynomial: the first coefficient
    base::EntityId heatTableId = 0; // Table: the TableDynamic of the specific heat against temperature
    double heatCoefficient2 = 0.0;  // Polynomial: the other coefficients
    double heatCoefficient3 = 0.0;
    double heatCoefficient4 = 0.0;
};

} // namespace oor::model
