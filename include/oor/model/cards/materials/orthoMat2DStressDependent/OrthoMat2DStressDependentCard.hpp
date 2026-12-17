#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One OrthoMat2DStressDependent card: the nonlinear elastic (NLELAST) properties of an OrthoMat2D, the orthotropic
// material of the plane stress and shell elements, in SOL 400. Each field holds the ID of a TableOneVariable,
// TableMultiVariableOrdered or TableMultiVariableByPoint (0 when blank: the property is not a table): a table whose
// entry may be a function of up to four variables (strain, temperature, strain rate, ...). The TableOneVariable,
// TableMultiVariableOrdered and TableMultiVariableByPoint cards are typed, so the IDs are references to them.
//
// Record: OrthoMat2DStressDependent;id;youngsModulus1TableId;youngsModulus2TableId;poissonRatio12TableId;
//     shearModulus12TableId;shearModulus1ZTableId;shearModulus2ZTableId;densityTableId;thermalExpansion1TableId;
//     thermalExpansion2TableId
struct OrthoMat2DStressDependentCard
{
    base::EntityId id = 0; // the OrthoMat2D that the card extends
    base::EntityId youngsModulus1TableId = 0;
    base::EntityId youngsModulus2TableId = 0;
    base::EntityId poissonRatio12TableId = 0;
    base::EntityId shearModulus12TableId = 0;
    base::EntityId shearModulus1ZTableId = 0;
    base::EntityId shearModulus2ZTableId = 0;
    base::EntityId densityTableId = 0;
    base::EntityId thermalExpansion1TableId = 0;
    base::EntityId thermalExpansion2TableId = 0;
};

} // namespace oor::model
