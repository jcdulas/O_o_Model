#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AxisymOrthoMat card: a linear orthotropic material for the axisymmetric elements (AxisymTria6InlineMat) and the
// PlaneCompProp and PlanePropNonlinearExt entries; x, theta (the azimuthal direction) and z are the material axes.
//
// Record: AxisymOrthoMat;id;youngsModulusX;youngsModulusTheta;youngsModulusZ;poissonRatioXth;poissonRatioThz;
//     poissonRatioZx;density;shearModulusZx;thermalExpansionX;thermalExpansionTheta;thermalExpansionZ;
//     referenceTemperature;structuralDamping
// The second line has its first two fields blank: shearModulusZx is field 11 (the format grid draws the two blank
// cells).
//
// youngsModulusX, youngsModulusTheta, youngsModulusZ and shearModulusZx are required; the three Poisson ratios,
// density, the expansion coefficients, referenceTemperature and structuralDamping are 0.0 when blank (the format gives
// no default for the ratios).
struct AxisymOrthoMatCard
{
    base::EntityId id = 0;
    double youngsModulusX = 0.0; // Young's moduli in the x, theta and z directions
    double youngsModulusTheta = 0.0;
    double youngsModulusZ = 0.0;
    double poissonRatioXth = 0.0; // coupled strain ratios
    double poissonRatioThz = 0.0;
    double poissonRatioZx = 0.0;
    double density = 0.0;
    double shearModulusZx = 0.0;    // shear modulus
    double thermalExpansionX = 0.0; // thermal expansion coefficients
    double thermalExpansionTheta = 0.0;
    double thermalExpansionZ = 0.0;
    double referenceTemperature = 0.0;
    double structuralDamping = 0.0; // structural damping coefficient
};

} // namespace oor::model
