#pragma once

#include "oor/analysis/validation/engine/CheckRegistry.hpp"

// The explicit solver family (SOL 700): what the cards of the Euler domain, the coupling, the airbags and the material
// models say that the reference checks do not: IDs that two kinds of card of one category share (the format
// wants the number of an equation of state unique among all the equation of state cards), a card that names the wrong
// kind of card, an EulerMeshGenerator that the cards around it contradict. One class per check, as in the other
// families.

namespace oor::analysis
{

// An equation of state card with the equationOfStateId of an equation of state of another card.
void addEosIdRepeatedCheck(CheckRegistry& registry);
// A shear model card with the setId of a shear model of another card.
void addShearModelIdRepeatedCheck(CheckRegistry& registry);
// A yield model card with the yieldModelId of a yield model of another card.
void addYieldModelIdRepeatedCheck(CheckRegistry& registry);
// A failure model card with the FID of a failure model of another card.
void addFailureModelIdRepeatedCheck(CheckRegistry& registry);

// The propId of an EulerMeshGenerator names a property that is not an EulerProp or an EulerRegionProp.
void addEulerMeshPropertyKindCheck(CheckRegistry& registry);
// An EulerMeshGenerator of meshType Adaptive that no EulerLagrangeCoupling names in its meshId.
void addEulerMeshAdaptWithoutCouplingCheck(CheckRegistry& registry);
// The matId of an EulerProp names a material that is not an EulerMat.
void addEulerMaterialKindCheck(CheckRegistry& registry);
// The porosityKind of a GasBagLeakage does not name the kind of the porosity card its porosityModelId finds.
void addGasBagLeakagePorosityTypeCheck(CheckRegistry& registry);
// The inflatorKind of an InflatorInlet does not name the kind of the inflator card its inflatorKindId finds.
void addInflatorTypeCheck(CheckRegistry& registry);
// An EulerCyclicFlowBoundary whose pairedBoundaryId is not the id of an EulerCyclicFlowBoundary that names it back.
void addEulerCyclicFlowBoundaryPairCheck(CheckRegistry& registry);

// An ExplicitParam setting given twice with different values.
void addExplicitParamRepeatedCheck(CheckRegistry& registry);
void addGasBagSwitchSurfaceCheck(CheckRegistry& registry);
void addGasBagHeatTransferTypeCheck(CheckRegistry& registry);
void addInitialConditionRegionShapeTypeCheck(CheckRegistry& registry);

// Adds the checks of the family, in the order they run.
void registerExplicitChecks(CheckRegistry& registry);

} // namespace oor::analysis
