#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <optional>

namespace oor::model
{

// One AnisoMat3D card: an anisotropic material for solid elements.
//
// Record: AnisoMat3D;id;stiffness11;stiffness12;stiffness13;stiffness14;stiffness15;stiffness16;stiffness22;
//     stiffness23;stiffness24;stiffness25;stiffness26;stiffness33;stiffness34;stiffness35;stiffness36;stiffness44;
//     stiffness45;stiffness46;stiffness55;stiffness56;stiffness66;density;thermalExpansion1;thermalExpansion2;
//     thermalExpansion3;thermalExpansion4;thermalExpansion5;thermalExpansion6;referenceTemperature;structuralDamping;
//     structuralDamping11;structuralDamping12;structuralDamping13;structuralDamping14;structuralDamping15;
//     structuralDamping16;structuralDamping22;structuralDamping23;structuralDamping24;structuralDamping25;
//     structuralDamping26;structuralDamping33;structuralDamping34;structuralDamping35;structuralDamping36;
//     structuralDamping44;structuralDamping45;structuralDamping46;structuralDamping55;structuralDamping56;
//     structuralDamping66
//
// The symmetric matrices are kept as the 21 values the card gives, in the order of the card (the upper triangle by
// rows: 11 12 13 14 15 16 22 23 24 25 26 33 34 35 36 44 45 46 55 56 66). Every blank is 0.0. The structural damping
// matrix is optional (when it is present the program ignores structuralDamping and uses it): a card without it
// has no `structuralDampingTerms`, a card with it keeps all 21 values, a blank one among them being 0.0.
struct AnisoMat3DCard
{
    base::EntityId id = 0;
    std::array<double, 21> stiffness = {}; // stiffness11 ... stiffness66: the material property matrix
    double density = 0.0;
    std::array<double, 6> thermalExpansion =
        {}; // thermalExpansion1 ... thermalExpansion6: thermal expansion coefficients
    double referenceTemperature = 0.0;
    double structuralDamping = 0.0;                               // structural damping coefficient
    std::optional<std::array<double, 21>>
        structuralDampingTerms; // structuralDamping11 ... structuralDamping66: the structural damping matrix
};

} // namespace oor::model
