#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <optional>

namespace oor::model
{

// One FabricMat card: a bi-directional woven fabric material for shell elements (SOL 700), a fabric with an optional
// coating.
//
// Record: FabricMat;id;density;coatingYoungsModulus;coatingPoissonRatio;coatingShearModulus;coatingDamping;
//     coatingCompressionScale;coatingThicknessPercent;warpModulusLinear;warpModulusQuadratic;warpAngle;
//     warpDirectionX;warpDirectionY;warpDirectionZ;weftModulusLinear;weftModulusQuadratic;weftAngle;weftDirectionX;
//     weftDirectionY;weftDirectionZ;shearFriction;shearModulus12;fiberDamping;fiberCompressionScale;lockAngle1;
//     lockAngle2
// density, warpModulusLinear and weftModulusLinear are greater than zero. coatingYoungsModulus, coatingPoissonRatio and
// coatingShearModulus (the coating, absent when blank) are needed two out of three when coatingThicknessPercent, the
// thickness percentage of the coating (0.0 to 100.0, 0.0 for no coating), is greater than zero. coatingDamping and
// fiberDamping (0.1) are the damping of the coating and of the fibres, coatingCompressionScale and
// fiberCompressionScale (1.0, from 0.0 to 1.0) scale their compressive stresses (0.0 gives a tension only model).
// warpModulusQuadratic and weftModulusQuadratic (0.0) are the quadratic coefficients of the moduli. The orientation of
// the fibres is given by the angles warpAngle and weftAngle (absent when blank) or, when they are not there, by the
// vectors (warpDirectionX, warpDirectionY, warpDirectionZ) (1.0, 0.0, 0.0) and (weftDirectionX, weftDirectionY,
// weftDirectionZ) (0.0, 1.0, 0.0) in the basic system. shearFriction is the shear coefficient of friction (0.0),
// shearModulus12 the shear modulus (absent when blank: computed from the two linear moduli) and lockAngle1 and
// lockAngle2 (10.0 and 15.0, not negative) the locking angles. The material ID is in the space every material type
// shares.
struct FabricMatCard
{
    base::EntityId id = 0;
    double density = 0.0;
    std::optional<double> coatingYoungsModulus;
    std::optional<double> coatingPoissonRatio;
    std::optional<double> coatingShearModulus;
    double coatingDamping = 0.1;
    double coatingCompressionScale = 1.0;
    double coatingThicknessPercent = 0.0;
    double warpModulusLinear = 0.0;
    double warpModulusQuadratic = 0.0;
    std::optional<double> warpAngle;
    std::array<double, 3> warpDirection = {1.0, 0.0, 0.0};
    double weftModulusLinear = 0.0;
    double weftModulusQuadratic = 0.0;
    std::optional<double> weftAngle;
    std::array<double, 3> weftDirection = {0.0, 1.0, 0.0};
    double shearFriction = 0.0;
    std::optional<double> shearModulus12;
    double fiberDamping = 0.1;
    double fiberCompressionScale = 1.0;
    double lockAngle1 = 10.0;
    double lockAngle2 = 15.0;
};

} // namespace oor::model
