#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/EulerFlowBoundaryProperty.hpp"
#include "oor/model/cards/explicit/EulerSolverType.hpp"

#include <vector>

namespace oor::model
{

// One EulerDefaultFlowBoundary card (SOL 700): the default flow boundary of an Euler mesh, which the free faces that no
// EulerFlowBoundary, EulerTimeFlowBoundary or other boundary names take. Without it those faces are walls. No other
// entry of the format has this name.
//
// Record: EulerDefaultFlowBoundary;id;solverType;<properties: propertyKind;propertyValue>
// id numbers the card. solverType is the kind of Eulerian material, Hydrodynamic when blank: Hydrodynamic, Strength,
// MultiMaterialHydrodynamic or MultiMaterialStrength (the other two words of an EulerProp, 1STORDER and 2NDORDER, are
// refused here; the card uses the enumeration of the EulerProp). The propertyKind<i> and propertyValue<i> pairs are the
// same as those of EulerFlowBoundary (an EulerMat for Material, numbers for VelocityX, VelocityY, VelocityZ, Pressure,
// Density and SpecificInternalEnergy, In, Out or Both for EulerFlowBoundary, an EulerHydrostaticPreset for
// EulerHydrostaticPreset), except that the format lists no Symmetry for EulerFlowBoundary. They are kept in the order
// written, and a pair whose two fields are blank is not a property.
struct EulerDefaultFlowBoundaryCard
{
    base::EntityId id = 0; // unique among the EulerDefaultFlowBoundary cards
    EulerSolverType solverType = EulerSolverType::Hydro;
    std::vector<EulerFlowBoundaryProperty> properties;
};

} // namespace oor::model
