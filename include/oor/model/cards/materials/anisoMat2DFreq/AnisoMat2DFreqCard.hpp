#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One AnisoMat2DFreq card: the frequency dependence of the properties of an AnisoMat2D (a shell element anisotropic
// material). Each field holds the ID of a TableDynamic (0 when blank: the property does not depend on the frequency)
// that replaces the property of the AnisoMat2D with the same id.
//
// Record: AnisoMat2DFreq;id;stiffness11TableId;stiffness12TableId;stiffness13TableId;stiffness22TableId;
//     stiffness23TableId;stiffness33TableId;structuralDampingTableId;structuralDamping11TableId;
//     structuralDamping12TableId;structuralDamping13TableId;structuralDamping22TableId;structuralDamping23TableId;
//     structuralDamping33TableId
// The properties are kept in `stiffnessTableIds` as (stiffness11TableId, stiffness12TableId, stiffness13TableId,
// stiffness22TableId, stiffness23TableId, stiffness33TableId) and in `structuralDampingTermTableIds` as
// (structuralDamping11TableId, structuralDamping12TableId, structuralDamping13TableId, structuralDamping22TableId,
// structuralDamping23TableId, structuralDamping33TableId); `structuralDampingTableId` is the structuralDampingTableId
// of the element. A table of structuralDampingTableId or of a GEij must be blank when the property of the AnisoMat2D is
// 0.0.
struct AnisoMat2DFreqCard
{
    static constexpr std::size_t TERMS = 6;

    base::EntityId id = 0; // the AnisoMat2D that the card extends
    std::array<base::EntityId, TERMS> stiffnessTableIds{};
    base::EntityId structuralDampingTableId = 0;
    std::array<base::EntityId, TERMS> structuralDampingTermTableIds{};
};

} // namespace oor::model
