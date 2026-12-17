#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One OrthoMat3DTemperature card: the temperature dependent properties of an OrthoMat3D. Each field holds the ID of a
// TableMaterial (0 when blank: the property does not depend on the temperature) that modifies the property of the same
// name on the OrthoMat3D with the same id. The format of this library does not describe it: the layout is
// the one of the OrthoMat3D, field by field.
//
// Record: OrthoMat3DTemperature;id;youngsModulus1TableId;youngsModulus2TableId;youngsModulus3TableId;
//     poissonRatio12TableId;poissonRatio13TableId;poissonRatio23TableId;shearModulus12TableId;shearModulus13TableId;
//     shearModulus23TableId;densityTableId;thermalExpansion1TableId;thermalExpansion2TableId;
//     thermalExpansion3TableId;structuralDampingTableId
// The cell of field 15 is blank (the OrthoMat3D keeps referenceTemperature there).
struct OrthoMat3DTemperatureCard
{
    base::EntityId id = 0; // the OrthoMat3D that the card extends
    base::EntityId youngsModulus1TableId = 0;
    base::EntityId youngsModulus2TableId = 0;
    base::EntityId youngsModulus3TableId = 0;
    base::EntityId poissonRatio12TableId = 0;
    base::EntityId poissonRatio13TableId = 0;
    base::EntityId poissonRatio23TableId = 0;
    base::EntityId shearModulus12TableId = 0;
    base::EntityId shearModulus13TableId = 0;
    base::EntityId shearModulus23TableId = 0;
    base::EntityId densityTableId = 0;
    base::EntityId thermalExpansion1TableId = 0;
    base::EntityId thermalExpansion2TableId = 0;
    base::EntityId thermalExpansion3TableId = 0;
    base::EntityId structuralDampingTableId = 0;
};

} // namespace oor::model
