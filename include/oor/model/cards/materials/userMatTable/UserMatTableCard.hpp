#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One UserMatTable card: the table variation of the properties of a UserMat (a user defined generic material of SOL
// 400).
//
// Record: UserMatTable;id;densityTableId;thermalExpansion1TableId;thermalExpansion2TableId;thermalExpansion3TableId;
//     structuralDampingTableId;tensionAllowableTableId;compressionAllowableTableId;shearAllowableTableId
// T(RHO) and T(A1) to T(A3) are the IDs of a TableMaterial or of a TableOneVariable, TableMultiVariableOrdered or
// TableMultiVariableByPoint (a table of the temperature and other variables), 0 when blank; T(structuralDamping),
// T(tensionAllowable), T(compressionAllowable) and T(shearAllowable) are material table IDs. When T(A1) is given and
// T(A2) and T(A3) are blank, the three expansion tables are T(A1).
struct UserMatTableCard
{
    base::EntityId id = 0; // the UserMat that the card extends
    base::EntityId densityTableId = 0;
    std::array<base::EntityId, 3> thermalExpansionTableIds{}; // T(A1), T(A2), T(A3)
    base::EntityId structuralDampingTableId = 0;
    base::EntityId tensionAllowableTableId = 0;
    base::EntityId compressionAllowableTableId = 0;
    base::EntityId shearAllowableTableId = 0;
};

} // namespace oor::model
