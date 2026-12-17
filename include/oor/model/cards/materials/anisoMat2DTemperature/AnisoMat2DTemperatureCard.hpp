#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One AnisoMat2DTemperature card: the temperature dependent properties of an AnisoMat2D. Each field holds the ID of a
// TableMaterial (0 when blank: the property does not depend on the temperature) that modifies the property of the same
// name on the AnisoMat2D with the same id.
//
// Record: AnisoMat2DTemperature;id;stiffness11TableId;stiffness12TableId;stiffness13TableId;stiffness22TableId;
//     stiffness23TableId;stiffness33TableId;densityTableId;thermalExpansion1TableId;thermalExpansion2TableId;
//     thermalExpansion3TableId;structuralDampingTableId;tensionAllowableTableId;compressionAllowableTableId;
//     shearAllowableTableId;structuralDamping11TableId;structuralDamping12TableId;structuralDamping13TableId;
//     structuralDamping22TableId;structuralDamping23TableId;structuralDamping33TableId
// The cells of fields 12 and 17 are blank (the format grid draws them). The three groups follow the order of
// the AnisoMat2D card: (11, 12, 13, 22, 23, 33) for the matrices.
//
// The T(Ai) table IDs may be negative: a negative ID is a table of thermal strains rather than of expansion
// coefficients; it names the TableMaterial that has that negative ID.
struct AnisoMat2DTemperatureCard
{
    base::EntityId id = 0;                                // the AnisoMat2D that the card extends
    std::array<base::EntityId, 6> stiffnessTableIds = {}; // T(G11) T(G12) T(G13) T(G22) T(G23) T(G33)
    base::EntityId densityTableId = 0;
    std::array<base::EntityId, 3> thermalExpansionTableIds = {}; // T(A1) T(A2) T(A3)
    base::EntityId structuralDampingTableId = 0;
    base::EntityId tensionAllowableTableId = 0;
    base::EntityId compressionAllowableTableId = 0;
    base::EntityId shearAllowableTableId = 0;
    std::array<base::EntityId, 6> structuralDampingTermTableIds =
        {}; // T(structuralDamping11) T(structuralDamping12) T(structuralDamping13) T(structuralDamping22)
            // T(structuralDamping23) T(structuralDamping33)
};

} // namespace oor::model
