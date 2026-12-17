#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One HeatFluxNodalLoad card: the heat flux at each grid point of one surface element.
//
// Record: HeatFluxNodalLoad;id;elemId;heatFlux1;heatFlux2;heatFlux3;heatFlux4;heatFlux5;heatFlux6;heatFlux7;heatFlux8
// The element is a HeatSurfaceSide, HeatSurfaceNodes or HeatSurfacePointOrLine element. A blank flux is 0.0 (the format
//  allows a blank): `heatFlux` has the eight values, and a value is written only when it is not zero.
struct HeatFluxNodalLoadCard
{
    static constexpr std::size_t POINT_COUNT = 8;

    base::EntityId id = 0;
    base::EntityId elemId = 0;
    std::array<double, POINT_COUNT> heatFlux = {};
};

} // namespace oor::model
