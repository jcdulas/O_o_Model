#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <optional>

namespace oor::model
{

// One OrthoMat2D card: an orthotropic material for shell elements.
//
// Record: OrthoMat2D;id;youngsModulus1;youngsModulus2;poissonRatio12;shearModulus12;shearModulus1Z;shearModulus2Z;
//     density;thermalExpansion1;thermalExpansion2;referenceTemperature;tensionStrength1;compressionStrength1;
//     tensionStrength2;compressionStrength2;shearStrength;structuralDamping;interactionTerm12;strainAllowables;
//     hashinUnidirectional;hashinUnidirectional1;hashinUnidirectional2;hashinUnidirectional3;hashinUnidirectional4;
//     hashinUnidirectional10;hashinUnidirectional11;hashinTape;hashinTape1;hashinTape2;hashinTape3;hashinTape4;
//     hashinTape5;hashinTape6;hashinTape10;hashinTape11;hashinTape12;hashinFabric;hashinFabric1;hashinFabric2;
//     hashinFabric3;hashinFabric4;hashinFabric5;hashinFabric6;hashinFabric10;hashinFabric11;hashinFabric12
//
// Dependent defaults are stored resolved: Xc is Xt and Yc is Yt when blank, and in the three optional groups of Hashin
// failure criteria each "compressive" or second value is the one before it when blank. A group is absent (an empty
// optional) unless the card has its keyword. shearModulus1Z and shearModulus2Z blank mean no transverse shear
// flexibility, i.e. an infinite shear modulus: they stay empty, so that no number stands for them and a value given is
// written as given.
struct OrthoMat2DCard
{
    base::EntityId id = 0;
    double youngsModulus1 = 0.0; // moduli of elasticity in the fiber and in the matrix direction
    double youngsModulus2 = 0.0;
    double poissonRatio12 = 0.0;
    double shearModulus12 = 0.0;          // in-plane shear modulus
    std::optional<double> shearModulus1Z; // transverse shear moduli in the 1-Z and 2-Z planes; blank is infinite
    std::optional<double> shearModulus2Z;
    double density = 0.0;
    double thermalExpansion1 = 0.0; // thermal expansion coefficients
    double thermalExpansion2 = 0.0;
    double referenceTemperature = 0.0;
    double tensionStrength1 = 0.0; // allowables in tension and compression, longitudinal and lateral, and in shear
    double compressionStrength1 = 0.0;
    double tensionStrength2 = 0.0;
    double compressionStrength2 = 0.0;
    double shearStrength = 0.0;
    double structuralDamping = 0.0;
    double interactionTerm12 = 0.0; // interaction term of the Tsai-Wu theory
    double strainAllowables = 0.0;  // 1.0 when the allowables are strains, blank for stresses

    std::optional<std::array<double, 6>>
        hashinUnidirectional; // hashinUnidirectional1 hashinUnidirectional2 hashinUnidirectional3 hashinUnidirectional4
                              // hashinUnidirectional10 hashinUnidirectional11
    std::optional<std::array<double, 9>> hashinTape; // hashinTape1 hashinTape2 hashinTape3 hashinTape4 hashinTape5
                                                     // hashinTape6 hashinTape10 hashinTape11 hashinTape12
    std::optional<std::array<double, 9>>
        hashinFabric; // hashinFabric1 hashinFabric2 hashinFabric3 hashinFabric4 hashinFabric5 hashinFabric6
                      // hashinFabric10 hashinFabric11 hashinFabric12
};

} // namespace oor::model
