#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>

namespace oor::model
{

// One PoroElasticMat card: an isotropic poroelastic material (the solid skeleton and the fluid of a porous medium),
// referenced by the SolidProp of a poroelastic solid. It goes in the Bulk Data of an AeroTrim component.
//
// Record: PoroElasticMat;id;solidMatId;fluidMatId;biotFactor;simplifiedModel;solidDensity;viscosity;
//     specificHeatRatio;prandtlNumber;porosity;tortuosity;flowResistivity;viscousLength;thermalLength
// simplifiedModel picks a simplified model: LumpedMass (a skeleton assumed extremely soft: its density is solidDensity
// or the one of the solidMatId), Rigid (a rigid skeleton, solidMatId left blank), MikiModel or DelanyBazleyModel
// (semi-empirical, porosity 1, solidMatId left blank, viscosity and porosity not needed).
struct PoroElasticMatCard
{
    base::EntityId id = 0;
    base::EntityId solidMatId =
        0; // the solidMatId of the skeleton (0 when blank: Rigid, MikiModel and DelanyBazleyModel)
    base::EntityId fluidMatId = 0;    // the fluidMatId of the fluid
    double biotFactor = 1.0;          // the Biot factor
    std::string simplifiedModel;      // LumpedMass, Rigid, MikiModel or DelanyBazleyModel; blank for the full model
    double solidDensity = 0.0;        // the solid density of LumpedMass
    double viscosity = 0.0;           // the dynamic viscosity of the fluid (0.0 when blank)
    double specificHeatRatio = 1.402; // the ratio of specific heats of the fluid
    double prandtlNumber = 0.71;      // the Prandtl number of the fluid
    double porosity = 0.0;            // the porosity (0.0 when blank)
    double tortuosity = 1.0;          // the tortuosity
    double flowResistivity = 0.0;     // the air flow resistivity
    double viscousLength = 0.0;       // the viscous characteristic length
    double thermalLength = 0.0;       // the thermal characteristic length
};

} // namespace oor::model
