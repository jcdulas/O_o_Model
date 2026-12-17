#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>

namespace oor::model
{

// The hyperelastic model of a HyperelasticMat card.
enum class HyperelasticMatModel : std::uint8_t
{
    Mooney, // MooneyRivlin: the generalised Mooney-Rivlin model (the default)
    Ogden,  // Ogden
    Foam,   // Foam
    Aboyce, // ArrudaBoyce: Arruda-Boyce
    Gent,   // Gent
    Ghem1, // GeneralHyperelasticModel1 to GeneralHyperelasticModel6: a user strain energy function, nothing else on the
           // card
    Ghem2,
    Ghem3,
    Ghem4,
    Ghem5,
    Ghem6
};

// One HyperelasticMat card: a hyperelastic (rubber-like) material of SOL 400.
//
// Record:
//   HyperelasticMat;id;modelName;termCount;bulkModulus;density;thermalExpansion;referenceTemperature;
//     structuralDamping;ogdenModulus1;alphaCoefficient1;betaCoefficient1;ogdenModulus2;alphaCoefficient2;
//     betaCoefficient2;ogdenModulus3;alphaCoefficient3;betaCoefficient3;ogdenModulus4;alphaCoefficient4;
//     betaCoefficient4;ogdenModulus5;alphaCoefficient5;betaCoefficient5;coefficientD1;coefficientD2;coefficientD3;
//     coefficientD4;coefficientD5
//   HyperelasticMat;id;modelName;bulkModulus;density;thermalExpansion;referenceTemperature;structuralDamping;
//     rubberModulus;exponentOrModulus;invariantLimit;coefficientD1;coefficientD2;coefficientD3;coefficientD4;
//     coefficientD5
//   HyperelasticMat;id;modelName;bulkModulus;density;thermalExpansion;referenceTemperature;structuralDamping
//   HyperelasticMat;id;modelName;bulkModulus;density;thermalExpansion;referenceTemperature;structuralDamping;
//     coefficientC10;coefficientC01;coefficientD1;tensionTableId;equibiaxialTableId;simpleShearTableId;
//     pureShearTableId;volumetricTableId;coefficientC20;coefficientC11;coefficientC02;coefficientD2;
//     distortionalOrder;volumetricOrder;coefficientC30;coefficientC21;coefficientC12;coefficientC03;coefficientD3;
//     coefficientC40;coefficientC31;coefficientC22;coefficientC13;coefficientC04;coefficientD4;coefficientC50;
//     coefficientC41;coefficientC32;coefficientC23;coefficientC14;coefficientC05;coefficientD5
//
// The model selects the form: Ogden and Foam the first, ArrudaBoyce and Gent the second, MooneyRivlin (the default) the
// last. For GeneralHyperelasticModel1 to GeneralHyperelasticModel6 the record stops at structuralDamping.
//
// bulkModulus is the bulk modulus: absent (blank) for the automatic nearly incompressible value, -1.0 for the
// volumetric strain energy of the coefficientD<i>. density, thermalExpansion, referenceTemperature and
// structuralDamping are 0.0 when blank. What a model does not use stays at its default and is not written: a card that
// gives a value the model has no field for is an error. The constants of the Mooney-Rivlin model are kept in
// `coefficientsC` in the order coefficientC10 coefficientC01 coefficientC20 coefficientC11 coefficientC02
// coefficientC30 coefficientC21 coefficientC12 coefficientC03 coefficientC40 coefficientC31 coefficientC22
// coefficientC13 coefficientC04 coefficientC50 coefficientC41 coefficientC32 coefficientC23 coefficientC14
// coefficientC05; `coefficientsD` is coefficientD1 to coefficientD5 for MooneyRivlin, Ogden (not Foam), ArrudaBoyce and
// Gent. distortionalOrder is 2 when blank, volumetricOrder is 1, termCount is 1. The five tables are TableStress cards
// of the experiments from which the Cij and coefficientD<i> can be estimated (0 when blank). rubberModulus and N/E are
// 1.0 when blank and invariantLimit (Gent only) is 0.0.
struct HyperelasticMatCard
{
    static constexpr int DEFAULT_DISTORTIONAL_ORDER = 2;

    base::EntityId id = 0;
    HyperelasticMatModel model = HyperelasticMatModel::Mooney;
    std::optional<double> bulkModulus;
    double density = 0.0;
    double thermalExpansion = 0.0;
    double referenceTemperature = 0.0;
    double structuralDamping = 0.0;
    // MooneyRivlin
    std::array<double, 20> coefficientsC = {};
    base::EntityId tensionTableId = 0;
    base::EntityId equibiaxialTableId = 0;
    base::EntityId simpleShearTableId = 0;
    base::EntityId pureShearTableId = 0;
    base::EntityId volumetricTableId = 0;
    int distortionalOrder = DEFAULT_DISTORTIONAL_ORDER;
    int volumetricOrder = 1;
    // Ogden and Foam
    int termCount = 1;
    std::array<double, 5> ogdenModuli = {};
    std::array<double, 5> alpha = {};
    std::array<double, 5> beta = {}; // Foam only
    // ArrudaBoyce and Gent
    double rubberModulus = 1.0;
    double exponentOrModulus = 1.0;
    double invariantLimit = 0.0; // Gent only
    // MooneyRivlin, Ogden, ArrudaBoyce and Gent
    std::array<double, 5> coefficientsD = {};
};

} // namespace oor::model
