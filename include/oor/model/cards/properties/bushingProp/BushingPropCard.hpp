#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One BushingProp card: the property of a generalized spring-and-damper (Bushing).
//
// Record: BushingProp;id;<keyed sections>
//   Stiffness;stiffness1;stiffness2;stiffness3;stiffness4;stiffness5;stiffness6
//   Damping;damping1;damping2;damping3;damping4;damping5;damping6
//   StructuralDamping;structuralDamping1;structuralDamping2;structuralDamping3;structuralDamping4;structuralDamping5;
//     structuralDamping6
//   Recovery;stressFactorTranslational;stressFactorRotational;strainFactorTranslational;strainFactorRotational
//   Mass;mass
//   Thermal;alphaCoefficient;referenceTemperature;coincidentLength
//
// The card has the groups it needs and the others are not there: this value has all of them, each with the default of
// its blank values (0.0, and 1.0 for the recovery coefficients). when only structuralDamping1 is given and
// structuralDamping2 to structuralDamping6 are all blank, structuralDamping1 applies to all six directions;
// StructuralDamping is stored resolved, so `ge` holds the six values.
struct BushingPropCard
{
    base::EntityId id = 0;
    std::array<double, 6> stiffness = {};
    std::array<double, 6> damping = {};
    std::array<double, 6> structuralDamping = {};
    double stressFactorTranslational = 1.0; // stress recovery coefficients, translations and rotations
    double stressFactorRotational = 1.0;
    double strainFactorTranslational = 1.0; // strain recovery coefficients, translations and rotations
    double strainFactorRotational = 1.0;
    double mass = 0.0; // mass
    double alphaCoefficient = 0.0;
    double referenceTemperature = 0.0;
    double coincidentLength = 0.0; // length of a Bushing whose grid points coincide
};

} // namespace oor::model
