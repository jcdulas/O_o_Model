#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One AnisoMat3DFreq card: the frequency dependence of the properties of an AnisoMat3D (a solid element anisotropic
// material). Each field holds the ID of a TableDynamic (0 when blank: the property does not depend on the frequency)
// that replaces the property of the AnisoMat3D with the same id.
//
// Record: AnisoMat3DFreq;id;stiffness11TableId;stiffness12TableId;stiffness13TableId;stiffness14TableId;
//     stiffness15TableId;stiffness16TableId;stiffness22TableId;stiffness23TableId;stiffness24TableId;
//     stiffness25TableId;stiffness26TableId;stiffness33TableId;stiffness34TableId;stiffness35TableId;
//     stiffness36TableId;stiffness44TableId;stiffness45TableId;stiffness46TableId;stiffness55TableId;
//     stiffness56TableId;stiffness66TableId;structuralDampingTableId;structuralDamping11TableId;
//     structuralDamping12TableId;structuralDamping13TableId;structuralDamping14TableId;structuralDamping15TableId;
//     structuralDamping16TableId;structuralDamping22TableId;structuralDamping23TableId;structuralDamping24TableId;
//     structuralDamping25TableId;structuralDamping26TableId;structuralDamping33TableId;structuralDamping34TableId;
//     structuralDamping35TableId;structuralDamping36TableId;structuralDamping44TableId;structuralDamping45TableId;
//     structuralDamping46TableId;structuralDamping55TableId;structuralDamping56TableId;structuralDamping66TableId
// The Gij are kept in `stiffnessTableIds` in the order stiffness11TableId stiffness12TableId stiffness13TableId
// stiffness14TableId stiffness15TableId stiffness16TableId stiffness22TableId stiffness23TableId stiffness24TableId
// stiffness25TableId stiffness26TableId stiffness33TableId stiffness34TableId stiffness35TableId stiffness36TableId
// stiffness44TableId stiffness45TableId stiffness46TableId stiffness55TableId stiffness56TableId stiffness66TableId
// (the upper triangle of the matrix by rows, fields 2 to 22) and the GEij in `structuralDampingTermTableIds` in the
// same order (fields 33 to 53); `structuralDampingTableId` is the structuralDampingTableId of the element. A table of
// structuralDampingTableId or of a GEij must be blank when the property of the AnisoMat3D is 0.0.
struct AnisoMat3DFreqCard
{
    static constexpr std::size_t TERMS = 21;

    base::EntityId id = 0; // the AnisoMat3D that the card extends
    std::array<base::EntityId, TERMS> stiffnessTableIds{};
    base::EntityId structuralDampingTableId = 0;
    std::array<base::EntityId, TERMS> structuralDampingTermTableIds{};
};

} // namespace oor::model
