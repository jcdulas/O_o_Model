#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>

namespace oor::model
{

// The form of the stress-plastic strain function of an ElastoPlasticMat.
enum class ElastoPlasticMatForm : std::uint8_t
{
    Slope,  // Slope (the default): the yield stress yieldStress and one work hardening slope hardeningSlope
    Table,  // Table: a table stressStrainTableId
    Perfect // PerfectPlasticity: a perfectly plastic material
};

// The yield criterion (yieldCriterion).
enum class ElastoPlasticMatYield : std::uint8_t
{
    VonMises, // creepEquivalentStress (the default)
    Hill,     // Hill
    Barlat,   // BarlatYield
    LinMohr,  // LinearMohrCoulomb
    PblMohr,  // ParabolicMohrCoulomb
    ImpCreep  // implicitCreep
};

// The hardening rule (workHardening).
enum class ElastoPlasticMatHardening : std::uint8_t
{
    Isotropic,  // IsotropicHardening (the default)
    Kinematic,  // KinematicHardening
    Combined,   // CombinedHardening
    Chaboche,   // chabocheHardening
    JohnsonCook // johnsonCookHardening
};

// The option of the rate dependent group.
enum class ElastoPlasticMatRateOption : std::uint8_t
{
    Table, // Table (the default): the yield stress against strain rate is the table strainRateTableId
    Cowper // CowperSymonds: the Cowper and Symonds model with the constants hardeningOrRateCoefficient and
           // cowperExponent
};

// The option of the pressure dependent group.
enum class ElastoPlasticMatPressureOption : std::uint8_t
{
    Linear,   // Linear (the default): linear Mohr-Coulomb, mohrCoulombAlpha
    Parabolic // Parabolic: parabolic Mohr-Coulomb, mohrCoulombBeta
};

// The "Reffect" group: the rate dependent yield stress.
struct ElastoPlasticMatRateGroup
{
    ElastoPlasticMatRateOption option = ElastoPlasticMatRateOption::Table;
    base::EntityId strainRateTableId = 0; // TableStress of the yield stress against strain rate (Table)
    double cowperCoefficient = 1.0;       // Cowper and Symonds constants (CowperSymonds)
    double cowperExponent = 1.0;
};

// The "Press" group: the pressure dependent yield criteria.
struct ElastoPlasticMatPressureGroup
{
    ElastoPlasticMatPressureOption option = ElastoPlasticMatPressureOption::Linear;
    std::optional<double> mohrCoulombAlpha; // the parameter alpha of the linear model
    std::optional<double> mohrCoulombBeta;  // the parameter beta of the parabolic model
};

// One ElastoPlasticMat card: the elasto-plastic properties of a material of SOL 400 (it extends an IsoMat, AnisoMat2D,
// OrthoMat3DNonlinear, OrthoMat2D or AnisoMat3D).
//
// Record: ElastoPlasticMat;id;form;yieldStress;stressStrainTableId;yieldCriterion;workHardening;hardeningSlope;
//     <keyed sections>
//   RateEffect;groupOption;strainRateTableId;hardeningOrRateCoefficient;cowperExponent
//   AnisotropicYield;anisotropyRatio11;anisotropyRatio22;anisotropyRatio33;anisotropyRatio12;anisotropyRatio23;
//     anisotropyRatio31
//   PressureDependence;groupOption;mohrCoulombAlpha;mohrCoulombBeta
//   ChabocheHardening;chabocheYieldStress;saturatedIsotropicHardening;hardeningCoefficient;
//     hardeningOrRateCoefficient;kinematicRecallRate;viscousCoefficient;hardeningOrViscousExponent;
//     memoryHardeningLimit;memoryHardeningCoefficient;memoryEvolutionFactor
//   JohnsonCookHardening;johnsonCookYieldStress;hardeningCoefficient;hardeningOrViscousExponent;
//     hardeningOrRateCoefficient;thermalSofteningExponent;meltTemperature;roomTemperature;referenceStrainRate
//   ImplicitCreep;creepEquivalentStress
// The groups follow in any order, each once. The card keeps each as an optional value. A group goes with the model it
// is for (format: anisotropy with yieldCriterion = Hill or BarlatYield, pressureDependence with LinearMohrCoulomb or
// ParabolicMohrCoulomb, chabocheHardening with workHardening = chabocheHardening, johnsonCookHardening with
// workHardening = johnsonCookHardening, implicitCreep with yieldCriterion = implicitCreep).
//
// yieldStress is absent when blank, hardeningSlope is 0.0, form is Slope, yieldCriterion is creepEquivalentStress and
// workHardening is IsotropicHardening. stressStrainTableId is the TableStress (or the TableOneVariable,
// TableMultiVariableOrdered or TableMultiVariableByPoint) of form = Table (it is blank otherwise). The anisotropy
// ratios are 1.0 when blank; a blank constant of the other groups is 0.0; a blank mohrCoulombAlpha, mohrCoulombBeta or
// creepEquivalentStress is absent.
struct ElastoPlasticMatCard
{
    base::EntityId id = 0; // the material that the card extends
    ElastoPlasticMatForm form = ElastoPlasticMatForm::Slope;
    std::optional<double> yieldStress;
    base::EntityId stressStrainTableId = 0;
    ElastoPlasticMatYield yieldCriterion = ElastoPlasticMatYield::VonMises;
    ElastoPlasticMatHardening workHardening = ElastoPlasticMatHardening::Isotropic;
    double hardeningSlope = 0.0;
    std::optional<ElastoPlasticMatRateGroup> rateDependence;
    std::optional<std::array<double, 6>>
        anisotropy; // anisotropyRatio11 anisotropyRatio22 anisotropyRatio33 anisotropyRatio12 anisotropyRatio23
                    // anisotropyRatio31 (Hill) or thermalSofteningExponent hardeningOrRateCoefficient1
                    // hardeningOrRateCoefficient2 hardeningOrRateCoefficient3 hardeningOrRateCoefficient6 and a blank
                    // sixth (Barlat)
    std::optional<ElastoPlasticMatPressureGroup> pressureDependence;
    std::optional<std::array<double, 10>>
        chabocheHardening; // chabocheYieldStress saturatedIsotropicHardening hardeningCoefficient
                           // hardeningOrRateCoefficient kinematicRecallRate viscousCoefficient
                           // hardeningOrViscousExponent memoryHardeningLimit memoryHardeningCoefficient
                           // memoryEvolutionFactor
    std::optional<std::array<double, 8>>
        johnsonCookHardening; // johnsonCookYieldStress hardeningCoefficient hardeningOrViscousExponent
                              // hardeningOrRateCoefficient thermalSofteningExponent meltTemperature roomTemperature
                              // referenceStrainRate
    bool implicitCreep = false;
    std::optional<double> creepEquivalentStress; // the equivalent stress of the implicitCreep group
};

} // namespace oor::model
