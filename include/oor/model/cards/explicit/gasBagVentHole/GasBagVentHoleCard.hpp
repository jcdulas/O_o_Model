#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"

#include <optional>

namespace oor::model
{

// One GasBagVentHole card (SOL 700): a hole in an EulerLagrangeCoupling or GasBag surface through which gas flows to
// the environment (a vent of an air bag). A GasBagLeakage of porosityKind GasBagVentHole names it.
//
// Record: GasBagVentHole;id;holeSize;flowDirection;environmentPressure;environmentDensity;environmentEnergy;
//     environmentSpecificHeat;matId
// The format names the first field both id and spallModelId; the card uses id, the name of the layout. holeSize is the
// flow method (Small when blank: one dimensional flow through a small orifice; Large: the velocity method of an
// Eulerian air bag), flowDirection the allowed direction (Both when blank). environmentPressure, environmentDensity and
// environmentEnergy are the pressure, density and specific internal energy of the environment, which must be consistent
// with an ideal gas; the three are required. environmentSpecificHeat is the specific heat of the environment at
// constant pressure, needed only where the gas constants are updated. matId is the EulerMat of the environment gas,
// used only for an Eulerian air bag with the multi-material solver and holeSize Large: blank otherwise.
struct GasBagVentHoleCard
{
    base::EntityId id = 0; // unique among the GasBagVentHole cards
    HoleSize size = HoleSize::Small;
    FlowDirection flow = FlowDirection::Both;
    double environmentPressure = 0.0;              // the environment pressure
    double environmentDensity = 0.0;               // the environment density
    double environmentEnergy = 0.0;                // the environment specific internal energy
    std::optional<double> environmentSpecificHeat; // the environment specific heat at constant pressure
    base::EntityId matId = 0;                      // an EulerMat, 0 when blank
};

} // namespace oor::model
