#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One OrthoMat2DFreq card: the frequency dependence of the properties of an OrthoMat2D (a shell element orthotropic
// material). Each field holds the ID of a TableDynamic (0 when blank: the property does not depend on the frequency)
// that replaces the property of the OrthoMat2D with the same id.
//
// Record: OrthoMat2DFreq;id;youngsModulus1TableId;youngsModulus2TableId;poissonRatio12TableId;shearModulus12TableId;
//     shearModulus1ZTableId;shearModulus2ZTableId;structuralDampingTableId
// structuralDampingTableId must be blank when the structuralDampingTableId of the OrthoMat2D is 0.0.
struct OrthoMat2DFreqCard
{
    base::EntityId id = 0; // the OrthoMat2D that the card extends
    base::EntityId youngsModulus1TableId = 0;
    base::EntityId youngsModulus2TableId = 0;
    base::EntityId poissonRatio12TableId = 0;
    base::EntityId shearModulus12TableId = 0;
    base::EntityId shearModulus1ZTableId = 0;
    base::EntityId shearModulus2ZTableId = 0;
    base::EntityId structuralDampingTableId = 0;
};

} // namespace oor::model
