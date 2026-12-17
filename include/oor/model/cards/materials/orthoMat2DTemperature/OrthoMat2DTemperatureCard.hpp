#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One OrthoMat2DTemperature card: the temperature dependent properties of an OrthoMat2D. Each field holds the ID of a
// TableMaterial (0 when blank: the property does not depend on the temperature) that modifies the property of the same
// name on the OrthoMat2D with the same id.
//
// Record: OrthoMat2DTemperature;id;youngsModulus1TableId;youngsModulus2TableId;poissonRatio12TableId;
//     shearModulus12TableId;shearModulus1ZTableId;shearModulus2ZTableId;densityTableId;thermalExpansion1TableId;
//     thermalExpansion2TableId;tensionStrength1TableId;compressionStrength1TableId;tensionStrength2TableId;
//     compressionStrength2TableId;shearStrengthTableId;structuralDampingTableId;interactionTerm12TableId
// The cell of field 11 is blank (the OrthoMat2D keeps referenceTemperature there: the format grid draws it).
//
// The T(A1) and T(A2) table IDs may be negative: a negative ID is a table of thermal strains rather than of expansion
// coefficients; it names the TableMaterial that has that negative ID.
struct OrthoMat2DTemperatureCard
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
    base::EntityId tensionStrength1TableId = 0;
    base::EntityId compressionStrength1TableId = 0;
    base::EntityId tensionStrength2TableId = 0;
    base::EntityId compressionStrength2TableId = 0;
    base::EntityId shearStrengthTableId = 0;
    base::EntityId structuralDampingTableId = 0;
    base::EntityId interactionTerm12TableId = 0;
};

} // namespace oor::model
