#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One AnisoMat3DTemperature card: the temperature dependent properties of an AnisoMat3D. Each field holds the ID of a
// the material table (0 when blank: the property does not depend on the temperature) that modifies the property of the
// same name on the AnisoMat3D with the same id.
//
// Record: AnisoMat3DTemperature;id;stiffness11TableId;stiffness12TableId;stiffness13TableId;stiffness14TableId;
//     stiffness15TableId;stiffness16TableId;stiffness22TableId;stiffness23TableId;stiffness24TableId;
//     stiffness25TableId;stiffness26TableId;stiffness33TableId;stiffness34TableId;stiffness35TableId;
//     stiffness36TableId;stiffness44TableId;stiffness45TableId;stiffness46TableId;stiffness55TableId;
//     stiffness56TableId;stiffness66TableId;densityTableId;thermalExpansion1TableId;thermalExpansion2TableId;
//     thermalExpansion3TableId;thermalExpansion4TableId;thermalExpansion5TableId;thermalExpansion6TableId;
//     structuralDampingTableId;structuralDamping11TableId;structuralDamping12TableId;structuralDamping13TableId;
//     structuralDamping14TableId;structuralDamping15TableId;structuralDamping16TableId;structuralDamping22TableId;
//     structuralDamping23TableId;structuralDamping24TableId;structuralDamping25TableId;structuralDamping26TableId;
//     structuralDamping33TableId;structuralDamping34TableId;structuralDamping35TableId;structuralDamping36TableId;
//     structuralDamping44TableId;structuralDamping45TableId;structuralDamping46TableId;structuralDamping55TableId;
//     structuralDamping56TableId;structuralDamping66TableId
// The cells of fields 30 (the AnisoMat3D keeps referenceTemperature there) and 32 are blank.
//
// The groups are kept as the 21 values the card gives, in the order of the card (the upper triangle by rows: 11 12 13
// 14 15 16 22 23 24 25 26 33 34 35 36 44 45 46 55 56 66).
struct AnisoMat3DTemperatureCard
{
    base::EntityId id = 0;                                 // the AnisoMat3D that the card extends
    std::array<base::EntityId, 21> stiffnessTableIds = {}; // T(G11) ... T(G66)
    base::EntityId densityTableId = 0;
    std::array<base::EntityId, 6> thermalExpansionTableIds = {}; // T(A1) ... T(A6)
    base::EntityId structuralDampingTableId = 0;
    std::array<base::EntityId, 21> structuralDampingTermTableIds =
        {}; // T(structuralDamping11) ... T(structuralDamping66)
};

} // namespace oor::model
