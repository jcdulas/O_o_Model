#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One AnisoMat2D card: an anisotropic material for two-dimensional elements.
//
// Record: AnisoMat2D;id;stiffness11;stiffness12;stiffness13;stiffness22;stiffness23;stiffness33;density;
//     thermalExpansion1;thermalExpansion2;thermalExpansion3;referenceTemperature;structuralDamping;tensionAllowable;
//     compressionAllowable;shearAllowable;stressFrameId;structuralDamping11;structuralDamping12;structuralDamping13;
//     structuralDamping22;structuralDamping23;structuralDamping33
//
// The symmetric matrices are kept as the six values the card gives, in the order of the card (11, 12, 13, 22, 23, 33).
// Every blank is 0.0 (the stress limits and the expansion coefficients included, as in IsoMat).
struct AnisoMat2DCard
{
    base::EntityId id = 0;
    std::array<double, 6> stiffness =
        {}; // stiffness11 stiffness12 stiffness13 stiffness22 stiffness23 stiffness33: the material property matrix
    double density = 0.0;
    std::array<double, 3> thermalExpansion =
        {}; // thermalExpansion1 thermalExpansion2 thermalExpansion3: thermal expansion coefficients
    double referenceTemperature = 0.0;
    double structuralDamping = 0.0; // structural damping coefficient
    double tensionAllowable = 0.0;  // stress limits (tension, compression, shear)
    double compressionAllowable = 0.0;
    double shearAllowable = 0.0;
    base::EntityId stressFrameId = 0;                  // material coordinate system, 0 for none
    std::array<double, 6> structuralDampingTerms =
        {}; // structuralDamping11 structuralDamping12 structuralDamping13 structuralDamping22 structuralDamping23
            // structuralDamping33: the structural damping matrix
};

} // namespace oor::model
