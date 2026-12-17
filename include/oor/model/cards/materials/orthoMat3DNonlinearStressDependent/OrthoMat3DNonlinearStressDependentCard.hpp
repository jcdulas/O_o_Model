#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One OrthoMat3DNonlinearStressDependent card: the nonlinear elastic (NLELAST) properties of an OrthoMat3DNonlinear,
// the 3D orthotropic material, in SOL 400. Each field holds the ID of a TableOneVariable, TableMultiVariableOrdered or
// TableMultiVariableByPoint (0 when blank: the property is not a table): a table whose entry may be a function of up to
// four variables (strain, temperature, strain rate, ...). The TableOneVariable, TableMultiVariableOrdered and
// TableMultiVariableByPoint cards are typed, so the IDs are references to them.
//
// Record: OrthoMat3DNonlinearStressDependent;id;youngsModulus1TableId;youngsModulus2TableId;youngsModulus3TableId;
//     poissonRatio12TableId;poissonRatio23TableId;poissonRatio31TableId;densityTableId;shearModulus12TableId;
//     shearModulus23TableId;shearModulus31TableId;thermalExpansion1TableId;thermalExpansion2TableId;
//     thermalExpansion3TableId
struct OrthoMat3DNonlinearStressDependentCard
{
    base::EntityId id = 0; // the OrthoMat3DNonlinear that the card extends
    base::EntityId youngsModulus1TableId = 0;
    base::EntityId youngsModulus2TableId = 0;
    base::EntityId youngsModulus3TableId = 0;
    base::EntityId poissonRatio12TableId = 0;
    base::EntityId poissonRatio23TableId = 0;
    base::EntityId poissonRatio31TableId = 0;
    base::EntityId densityTableId = 0;
    base::EntityId shearModulus12TableId = 0;
    base::EntityId shearModulus23TableId = 0;
    base::EntityId shearModulus31TableId = 0;
    base::EntityId thermalExpansion1TableId = 0;
    base::EntityId thermalExpansion2TableId = 0;
    base::EntityId thermalExpansion3TableId = 0;
};

} // namespace oor::model
