#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One HeatAnisoMat card: the anisotropic heat transfer material of a conduction element.
//
// Record: HeatAnisoMat;id;conductivityXx;conductivityXy;conductivityXz;conductivityYy;conductivityYz;conductivityZz;
//     specificHeat;density;heatGenerationFactor
// The conductivity matrix is [[conductivityXx conductivityXy conductivityXz] [conductivityXy conductivityYy
// conductivityYz] [conductivityXz conductivityYz conductivityZz]]. A blank conductivity is 0.0 and a blank specificHeat
// is 0.0; density and heatGenerationFactor are 1.0 when blank (format).
struct HeatAnisoMatCard
{
    base::EntityId id = 0;
    double conductivityXx = 0.0;
    double conductivityXy = 0.0;
    double conductivityXz = 0.0;
    double conductivityYy = 0.0;
    double conductivityYz = 0.0;
    double conductivityZz = 0.0;
    double specificHeat = 0.0;         // specific heat
    double density = 1.0;              // density
    double heatGenerationFactor = 1.0; // heat generation capability (the multiplier of HeatVolumeSourceLoad)
};

} // namespace oor::model
