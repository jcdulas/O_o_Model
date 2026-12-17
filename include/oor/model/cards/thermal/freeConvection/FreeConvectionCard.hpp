#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One FreeConvection card: the free convection boundary condition of a surface element.
//
// Record: FreeConvection;id;convectionPropId;filmNode;controlNode;ambientNode1;ambientNode2;ambientNode3;
//     ambientNode4;ambientNode5;ambientNode6;ambientNode7;ambientNode8
// id is the HeatSurfaceSide, HeatSurfaceNodes or HeatSurfacePointOrLine element, convectionPropId the
// FreeConvectionProp. filmNode (the film temperature point) and controlNode (the control point) are 0 when blank.
// ambientNode1 is the ambient point and a blank ambientNode2 to ambientNode8 is ambientNode1 (format): stored resolved
// and always written; an explicit 0 is no point. The points are grid points or scalar points (the ambient temperature
// of a convection is usually a scalar point).
struct FreeConvectionCard
{
    static constexpr std::size_t AMBIENT_COUNT = 8;

    base::EntityId id = 0;
    base::EntityId convectionPropId = 0;
    base::EntityId filmNode = 0;
    base::EntityId controlNode = 0;
    std::array<base::EntityId, AMBIENT_COUNT> ambientNodes = {};
};

} // namespace oor::model
