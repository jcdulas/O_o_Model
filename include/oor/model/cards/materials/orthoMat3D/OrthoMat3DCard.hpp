#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One OrthoMat3D card: an orthotropic material for solid elements (the format of this library does not
// describe it).
//
// Record: OrthoMat3D;id;youngsModulus1;youngsModulus2;youngsModulus3;poissonRatio12;poissonRatio13;poissonRatio23;
//     shearModulus12;shearModulus13;shearModulus23;density;thermalExpansion1;thermalExpansion2;thermalExpansion3;
//     referenceTemperature;structuralDamping
//
// youngsModulus1, youngsModulus2, youngsModulus3, the three Poisson ratios and the three shear moduli are required;
// density, the expansion coefficients, referenceTemperature and structuralDamping are 0.0 when blank.
struct OrthoMat3DCard
{
    base::EntityId id = 0;
    double youngsModulus1 = 0.0; // Young's moduli along the three material axes
    double youngsModulus2 = 0.0;
    double youngsModulus3 = 0.0;
    double poissonRatio12 = 0.0; // Poisson's ratios
    double poissonRatio13 = 0.0;
    double poissonRatio23 = 0.0;
    double shearModulus12 = 0.0; // shear moduli
    double shearModulus13 = 0.0;
    double shearModulus23 = 0.0;
    double density = 0.0;
    double thermalExpansion1 = 0.0; // thermal expansion coefficients
    double thermalExpansion2 = 0.0;
    double thermalExpansion3 = 0.0;
    double referenceTemperature = 0.0;
    double structuralDamping = 0.0; // structural damping coefficient
};

} // namespace oor::model
