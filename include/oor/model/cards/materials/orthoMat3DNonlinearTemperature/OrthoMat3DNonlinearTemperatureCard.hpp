#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One OrthoMat3DNonlinearTemperature card: the temperature dependent properties of an OrthoMat3DNonlinear (the 3D
// orthotropic material of SOL 400). Each field holds the ID of a TableMaterial (0 when blank: the property does not
// depend on the temperature) that modifies the property of the same name on the OrthoMat3DNonlinear with the same id.
//
// Record: OrthoMat3DNonlinearTemperature;id;youngsModulus1TableId;youngsModulus2TableId;youngsModulus3TableId;
//     poissonRatio12TableId;poissonRatio23TableId;poissonRatio31TableId;shearModulus12TableId;shearModulus23TableId;
//     shearModulus31TableId;thermalExpansion1TableId;thermalExpansion2TableId;thermalExpansion3TableId
// There is no T(density): field 8 is blank, as it is on the OrthoMat3DNonlinear card that has the density there.
struct OrthoMat3DNonlinearTemperatureCard
{
    base::EntityId id = 0; // the OrthoMat3DNonlinear that the card extends
    base::EntityId youngsModulus1TableId = 0;
    base::EntityId youngsModulus2TableId = 0;
    base::EntityId youngsModulus3TableId = 0;
    base::EntityId poissonRatio12TableId = 0;
    base::EntityId poissonRatio23TableId = 0;
    base::EntityId poissonRatio31TableId = 0;
    base::EntityId shearModulus12TableId = 0;
    base::EntityId shearModulus23TableId = 0;
    base::EntityId shearModulus31TableId = 0;
    base::EntityId thermalExpansion1TableId = 0;
    base::EntityId thermalExpansion2TableId = 0;
    base::EntityId thermalExpansion3TableId = 0;
};

} // namespace oor::model
