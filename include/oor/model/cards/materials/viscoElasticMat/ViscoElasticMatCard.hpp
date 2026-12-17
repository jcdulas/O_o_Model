#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <vector>

namespace oor::model
{

// The viscoelastic model of a ViscoElasticMat card.
enum class ViscoElasticMatModel : std::uint8_t
{
    Iso,     // IsotropicForm: isotropic, the terms in the fixed layout of at most five (shearModulus<i>, Tdi,
             // bulkModulus<i>, Tvi)
    Iso1,    // IsotropicForm1 (the default; Linear is another name): isotropic, any number of terms, one line each
    Mooney,  // MooneyRivlin: for a HyperelasticMat, the terms (Wdi, Tdi, Wvi, Tvi) in the fixed layout
    Ogden,   // Ogden
    Foam,    // Foam
    Mooney1, // MooneyRivlinModel1: one line a term
    Ogden1,  // OgdenModel1
    Foam1,   // FoamMaterial1
    Ortho,   // OrthotropicForm: orthotropic, two lines a term
    IsoLin   // IsotropicLinear: the linear isotropic model of SOL 700, one term (shortTimeShearModulus,
             // longTimeShearModulus, decayConstant, viscosity)
};

// One ViscoElasticMat card: the viscoelastic properties of a material of SOL 400 as a Prony series (it extends an
// IsoMat, AxisymOrthoMat, OrthoMat2D, OrthoMat3DNonlinear or HyperelasticMat).
//
// Record:
//   ViscoElasticMat;id;model;shortTimeShearModulus;longTimeShearModulus;decayConstant;viscosity
//   ViscoElasticMat;id;model;<terms: deviatoricRelaxationTime;youngsModulusX;youngsModulusY;youngsModulusZ;
//     poissonRatioXY;poissonRatioYZ;poissonRatioZX;shearModulusXY;shearModulusYZ;shearModulusZX>
//   ViscoElasticMat;id;model;solidThermalExpansion;liquidThermalExpansion;shearModulus1;deviatoricRelaxationTime1;
//     bulkModulus1;volumetricRelaxationTime1;shearModulus2;deviatoricRelaxationTime2;bulkModulus2;
//     volumetricRelaxationTime2;shearModulus3;deviatoricRelaxationTime3;bulkModulus3;volumetricRelaxationTime3;
//     shearModulus4;deviatoricRelaxationTime4;bulkModulus4;volumetricRelaxationTime4;shearModulus5;
//     deviatoricRelaxationTime5;bulkModulus5;volumetricRelaxationTime5
//   ViscoElasticMat;id;model;solidThermalExpansion;liquidThermalExpansion;<terms: shearModulus;
//     deviatoricRelaxationTime;bulkModulus;volumetricRelaxationTime>
//
// IsotropicLinear (the SOL 700 form, the first one) gives the short-time and long-time shear moduli, the decay constant
// and the shear viscosity; the card keeps them as the single term (shortTimeShearModulus, longTimeShearModulus,
// decayConstant, viscosity) of `terms`, and has no solidThermalExpansion and liquidThermalExpansion.
//
// solidThermalExpansion and liquidThermalExpansion (the coefficients of thermal expansion of the solid and of the
// liquid) are 0.0 when blank and not used by OrthotropicForm. Every blank value of a term is 0.0. `terms` keeps the
// terms of the models above OrthotropicForm as (shearModulus or WD, deviatoricRelaxationTime, bulkModulus or WV,
// volumetricRelaxationTime), `orthoTerms` those of OrthotropicForm as (deviatoricRelaxationTime, youngsModulusX,
// youngsModulusY, youngsModulusZ, poissonRatioXY, poissonRatioYZ, poissonRatioZX, shearModulusXY, shearModulusYZ,
// shearModulusZX). The fixed layouts hold five terms at most; a card keeps the terms up to the last one that has a
// value.
struct ViscoElasticMatCard
{
    base::EntityId id = 0; // the material that the card extends
    ViscoElasticMatModel model = ViscoElasticMatModel::Iso1;
    double solidThermalExpansion = 0.0;
    double liquidThermalExpansion = 0.0;
    std::vector<std::array<double, 4>> terms;
    std::vector<std::array<double, 10>> orthoTerms;
};

} // namespace oor::model
