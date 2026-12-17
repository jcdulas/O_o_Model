#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One HyperelasticPolynomialMat card: a hyperelastic (rubber-like) material, the generalised Mooney-Rivlin strain
// energy function.
//
// Record: HyperelasticPolynomialMat;id;coefficientA10;coefficientA01;coefficientD1;density;thermalExpansion;
//     referenceTemperature;structuralDamping;distortionalOrder;volumetricOrder;coefficientA20;coefficientA11;
//     coefficientA02;coefficientD2;coefficientA30;coefficientA21;coefficientA12;coefficientA03;coefficientD3;
//     coefficientA40;coefficientA31;coefficientA22;coefficientA13;coefficientA04;coefficientD4;coefficientA50;
//     coefficientA41;coefficientA32;coefficientA23;coefficientA14;coefficientA05;coefficientD5;tensionTableId;
//     equibiaxialTableId;simpleShearTableId;pureShearTableId;volumetricTableId
// A Mooney-Rivlin or neo-Hookean material needs no continuation line.
//
// coefficientD1 depends on coefficientA10 and coefficientA01 when it is blank (10^3 (coefficientA10 + coefficientA01)):
// it is stored resolved and always written. The other blank values are 0.0, distortionalOrder and volumetricOrder are 1
// when blank. The constants of the higher orders are kept in two arrays in the order of the card: `coefficientsA` has
// coefficientA20 coefficientA11 coefficientA02 coefficientA30 coefficientA21 coefficientA12 coefficientA03
// coefficientA40 coefficientA31 coefficientA22 coefficientA13 coefficientA04 coefficientA50 coefficientA41
// coefficientA32 coefficientA23 coefficientA14 coefficientA05 and `coefficientsD` has coefficientD2 coefficientD3
// coefficientD4 coefficientD5. A table ID is 0 when blank; the tables are TableStress cards of the experiments from
// which the constants can be estimated (they replace the constants given on the card).
struct HyperelasticPolynomialMatCard
{
    base::EntityId id = 0;
    double coefficientA10 = 0.0;
    double coefficientA01 = 0.0;
    double coefficientD1 = 0.0;
    double density = 0.0;          // mass density
    double thermalExpansion = 0.0; // coefficient of volumetric thermal expansion
    double referenceTemperature = 0.0;
    double structuralDamping = 0.0;
    int distortionalOrder = 1; // orders of the distortional and of the volumetric strain energy polynomials
    int volumetricOrder = 1;
    std::array<double, 18> coefficientsA =
        {}; // coefficientA20 coefficientA11 coefficientA02 coefficientA30 coefficientA21 coefficientA12 coefficientA03
            // coefficientA40 coefficientA31 coefficientA22 coefficientA13 coefficientA04 coefficientA50 coefficientA41
            // coefficientA32 coefficientA23 coefficientA14 coefficientA05
    std::array<double, 4> coefficientsD = {}; // coefficientD2 coefficientD3 coefficientD4 coefficientD5
    base::EntityId tensionTableId = 0;        // TableStress of simple tension/compression data
    base::EntityId equibiaxialTableId = 0;    // equibiaxial tension
    base::EntityId simpleShearTableId = 0;    // simple shear
    base::EntityId pureShearTableId = 0;      // pure shear
    base::EntityId volumetricTableId = 0;     // pure volumetric compression
};

} // namespace oor::model
