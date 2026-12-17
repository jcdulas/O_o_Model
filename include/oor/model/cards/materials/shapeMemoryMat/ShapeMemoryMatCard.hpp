#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <optional>

namespace oor::model
{

// One ShapeMemoryMat card: a shape memory alloy of SOL 400.
//
// Record: ShapeMemoryMat;id;model;referenceTemperature;maximumDetwinningStrain;austeniteYoungsModulus;
//     austenitePoissonRatio;austeniteThermalExpansion;austeniteStressLimit;austeniteDensity;
//     transformationStartStress;transformationFinishStress;austeniteStressSlope;martensiteYoungsModulus;
//     martensitePoissonRatio;martensiteThermalExpansion;martensiteStressLimit;martensiteDensity;reverseStartStress;
//     reverseFinishStress;martensiteStressSlope;transformationVolumeChange;martensiteFraction;effectiveStressLimit;
//     maximumStress;gFunction0;gFunctionA;gFunctionB;gFunctionC;gFunctionD;gFunctionE;gFunctionF;gFunctionMaximum
// model is 1 (the mechanical, Auricchio, model) or 2 (the thermo-mechanical, Asaro-Sayeedvafa, model). The last two
// lines are for the thermo-mechanical model only (the format gets the mechanical model by ignoring them).
// Every blank value is 0.0. The material ID is in the space every material type shares.
struct ShapeMemoryMatCard
{
    static constexpr std::size_t PHASE_VALUES = 8;
    static constexpr std::size_t THERMO_VALUES = 12;

    base::EntityId id = 0;
    int model = 1;
    double referenceTemperature = 0.0; // the reference temperature of the stresses
    // The maximum deformation obtained by detwinning (mechanical), or the one of the equivalent strain.
    double maximumDetwinningStrain = 0.0;
    // The austenite and the martensite as (E, NU, ALPHA, SIGMA, RHO, SIGMA-S start, SIGMA-F finish, C).
    std::array<double, PHASE_VALUES> austenite{};
    std::array<double, PHASE_VALUES> martensite{};
    // (transformationVolumeChange, martensiteFraction, SIGMA-effectiveness, SIGMA-MAX, gFunction0, gFunctionA,
    // gFunctionB, gFunctionC, gFunctionD, gFunctionE, gFunctionF, gFunctionMaximum); absent for the mechanical model.
    std::optional<std::array<double, THERMO_VALUES>> thermo;
};

} // namespace oor::model
