#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One HeatAnisoMatTemperature card: the temperature dependent properties of a HeatAnisoMat (anisotropic thermal
// conductivity). Each field holds the ID of a TableMaterial (0 when blank: the property does not depend on the
// temperature) whose function multiplies the property of the same name on the HeatAnisoMat with the same id.
//
// Record: HeatAnisoMatTemperature;id;conductivityXxTableId;conductivityXyTableId;conductivityXzTableId;
//     conductivityYyTableId;conductivityYzTableId;conductivityZzTableId;specificHeatTableId;
//     heatGenerationFactorTableId
// T(heatGenerationFactor) is field 10 (the format grid draws the blank cell before it). This card follows the format
// , whose fields are those of the HeatAnisoMat one for one.
//
// The HeatAnisoMat card is not typed yet: until it is, the ID is a reference to a material
// that the reference check cannot resolve.
struct HeatAnisoMatTemperatureCard
{
    base::EntityId id = 0; // the HeatAnisoMat that the card extends
    base::EntityId conductivityXxTableId = 0;
    base::EntityId conductivityXyTableId = 0;
    base::EntityId conductivityXzTableId = 0;
    base::EntityId conductivityYyTableId = 0;
    base::EntityId conductivityYzTableId = 0;
    base::EntityId conductivityZzTableId = 0;
    base::EntityId specificHeatTableId = 0;
    base::EntityId heatGenerationFactorTableId = 0;
};

} // namespace oor::model
