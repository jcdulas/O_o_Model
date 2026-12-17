#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>

namespace oor::model
{

// One OrthoMat3DNonlinear card: a 3D orthotropic material of SOL 400 and SOL 700, with the yield condition of a plastic
// one (also read by the solid composite elements of the linear sequences).
//
// Record: OrthoMat3DNonlinear;id;youngsModulus1;youngsModulus2;youngsModulus3;poissonRatio12;poissonRatio23;
//     poissonRatio31;density;shearModulus12;shearModulus23;shearModulus31;thermalExpansion1;thermalExpansion2;
//     thermalExpansion3;referenceTemperature;structuralDamping;yieldCriterion;hardeningRule;yieldStress;
//     yieldStressRatio11;yieldStressRatio22;yieldStressRatio33;yieldStressRatio12;yieldStressRatio23;
//     yieldStressRatio31;materialAxes;propertiesFile;vector1X;vector1Y;vector1Z;vector2X;vector2Y;vector2Z
// The constants are in the material axes. poissonRatio23 and the shear moduli are meant to be given, but a card that
// gives only youngsModulus1, youngsModulus2, youngsModulus3 and poissonRatio12 is common: a blank one is 0.0 here. The
// yield stress ratios Rij (Hill, yieldCriterion 2) and the Barlat exponent m and coefficients Ci (yieldCriterion 3)
// share their fields: yieldStressRatio11 and m, yieldStressRatio22 and C1, yieldStressRatio33 and C2,
// yieldStressRatio12 and C3, yieldStressRatio23 and C6; yieldStressRatio31 is Hill's alone. Their defaults (1.0 for a
// ratio or a coefficient, 2.0 for m) depend on yieldCriterion, so a blank field is kept blank.
struct OrthoMat3DNonlinearCard
{
    base::EntityId id = 0; // the material ID (the material ID space)
    double youngsModulus1 = 0.0;
    double youngsModulus2 = 0.0;
    double youngsModulus3 = 0.0;
    double poissonRatio12 = 0.0;
    double poissonRatio23 = 0.0;
    double poissonRatio31 = 0.0; // a blank poissonRatio31 is poissonRatio23: stored resolved
    double density = 0.0;
    double shearModulus12 = 0.0;
    double shearModulus23 = 0.0;
    double shearModulus31 = 0.0;
    double thermalExpansion1 = 0.0;
    double thermalExpansion2 = 0.0;
    double thermalExpansion3 = 0.0;
    double referenceTemperature = 0.0;
    double structuralDamping = 0.0;
    std::int32_t yieldCriterion = 1; // -1 elastic, 1 von Mises, 2 Hill, 3 Barlat, 4 viscoplasticity by user subroutine
    std::int32_t hardeningRule = 1;  // 1 isotropic, 2 kinematic, 3 combined work hardening
    std::optional<double> yieldStress; // the equivalent tensile yield stress; blank is the program's default
    // yieldStressRatio11 or m, yieldStressRatio22 or C1, yieldStressRatio33 or C2, yieldStressRatio12 or C3,
    // yieldStressRatio23 or C6, yieldStressRatio31 (blank: the default of the yield condition)
    std::array<std::optional<double>, 6> yieldFields{};
    std::string materialAxes = "Elements"; // materialAxes: Vector, Elements, ElemMatOrientation or ElemPropOrientation
    std::string propertiesFile;            // the file of the material properties (ElemMatOrientation)
    std::array<double, 3> vector1{};       // the first vector of Vector (vector1X, vector1Y, vector1Z)
    std::array<double, 3> vector2{};       // the second vector of Vector (vector2X, vector2Y, vector2Z)
};

} // namespace oor::model
