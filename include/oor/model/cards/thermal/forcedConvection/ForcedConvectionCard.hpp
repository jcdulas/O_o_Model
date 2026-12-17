#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One ForcedConvection card: the forced convection boundary condition of a HeatSurfacePointOrLine surface element of
// type ForcedConvectionTube.
//
// Record: ForcedConvection;id;convectionPropId;filmNode;massFlowNode;ambientNode1;ambientNode2;massFlowFactor
// id is the HeatSurfacePointOrLine element, convectionPropId the ForcedConvectionProp. filmNode (the film temperature
// point) and massFlowNode (the point that holds the mass flow rate, or the ID of a HeatController thermostat) are 0
// when blank. ambientNode1 is the ambient point and a blank ambientNode2 is ambientNode1 (stored resolved, always
// written). massFlowFactor is the multiplier of the mass flow rate: 1.0 when blank, and it must be positive when
// massFlowNode is 0.
struct ForcedConvectionCard
{
    base::EntityId id = 0;
    base::EntityId convectionPropId = 0;
    base::EntityId filmNode = 0;
    base::EntityId massFlowNode = 0;
    base::EntityId ambientNode1 = 0;
    base::EntityId ambientNode2 = 0;
    double massFlowFactor = 1.0;
};

} // namespace oor::model
