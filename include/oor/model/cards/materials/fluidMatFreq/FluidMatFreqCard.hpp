#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One FluidMatFreq card: the frequency dependence of the properties of a FluidMat (a fluid material). Each field holds
// the ID of a TableDynamic (0 when blank: the property does not depend on the frequency) that replaces the property of
// the FluidMat with the same id.
//
// Record: FluidMatFreq;id;bulkModulusTableId;densityTableId;soundSpeedTableId;structuralDampingTableId;
//     normalizedAdmittanceTableId
// densityTableId and soundSpeedTableId are used in SOL 108 only. The structuralDampingTableId of the FluidMat must not
// be 0 for the structuralDampingTableId table to be of use, and a normalizedAdmittanceTableId table takes precedence
// over the normalizedAdmittanceTableId of the FluidMat (which is multiplied by the frequency otherwise).
struct FluidMatFreqCard
{
    base::EntityId id = 0; // the FluidMat that the card extends
    base::EntityId bulkModulusTableId = 0;
    base::EntityId densityTableId = 0;
    base::EntityId soundSpeedTableId = 0;
    base::EntityId structuralDampingTableId = 0;
    base::EntityId normalizedAdmittanceTableId = 0;
};

} // namespace oor::model
