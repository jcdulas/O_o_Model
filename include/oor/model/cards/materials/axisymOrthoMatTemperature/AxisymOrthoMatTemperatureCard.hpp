#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AxisymOrthoMatTemperature card: the temperature dependent properties of an AxisymOrthoMat. Each field holds the
// ID of a TableMaterial (0 when blank: the property does not depend on the temperature) that modifies the property of
// the same name on the AxisymOrthoMat with the same id.
//
// Record: AxisymOrthoMatTemperature;id;youngsModulusXTableId;youngsModulusThetaTableId;youngsModulusZTableId;
//     poissonRatioXthTableId;poissonRatioThzTableId;poissonRatioZxTableId;densityTableId;shearModulusZxTableId;
//     thermalExpansionXTableId;thermalExpansionThetaTableId;thermalExpansionZTableId;structuralDampingTableId
// The fields follow the AxisymOrthoMat card (youngsModulusZ is field 4, shearModulusZx field 11); the cells of fields
// 9, 10 and 15 are blank, and T(youngsModulusZ) is field 4.
struct AxisymOrthoMatTemperatureCard
{
    base::EntityId id = 0; // the AxisymOrthoMat that the card extends
    base::EntityId youngsModulusXTableId = 0;
    base::EntityId youngsModulusThetaTableId = 0;
    base::EntityId youngsModulusZTableId = 0;
    base::EntityId poissonRatioXthTableId = 0;
    base::EntityId poissonRatioThzTableId = 0;
    base::EntityId poissonRatioZxTableId = 0;
    base::EntityId densityTableId = 0;
    base::EntityId shearModulusZxTableId = 0;
    base::EntityId thermalExpansionXTableId = 0;
    base::EntityId thermalExpansionThetaTableId = 0;
    base::EntityId thermalExpansionZTableId = 0;
    base::EntityId structuralDampingTableId = 0;
};

} // namespace oor::model
