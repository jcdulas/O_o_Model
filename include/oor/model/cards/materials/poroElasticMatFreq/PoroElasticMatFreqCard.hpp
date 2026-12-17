#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One PoroElasticMatFreq card: the frequency dependent properties of an isotropic poroelastic material (it extends the
// IsoMat with the same ID, and a PoroElasticMat refers to it). Each field holds the ID of a TableMaterial (0 when
// blank: the property does not depend on the frequency). The card belongs to the trim component part of the deck (BEGIN
// BULK TrimComponent).
//
// Record: PoroElasticMatFreq;id;youngsModulusTableId;shearModulusTableId;poissonRatioTableId;densityTableId;
//     thermalExpansionTableId;structuralDampingTableId;tensionAllowableTableId;compressionAllowableTableId;
//     shearAllowableTableId
struct PoroElasticMatFreqCard
{
    base::EntityId id = 0; // the IsoMat that the card extends
    base::EntityId youngsModulusTableId = 0;
    base::EntityId shearModulusTableId = 0;
    base::EntityId poissonRatioTableId = 0;
    base::EntityId densityTableId = 0;
    base::EntityId thermalExpansionTableId = 0;
    base::EntityId structuralDampingTableId = 0;
    base::EntityId tensionAllowableTableId = 0;
    base::EntityId compressionAllowableTableId = 0;
    base::EntityId shearAllowableTableId = 0;
};

} // namespace oor::model
