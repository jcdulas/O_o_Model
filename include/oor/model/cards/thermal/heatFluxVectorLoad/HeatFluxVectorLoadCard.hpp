#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/thermal/ThermalRuns.hpp"

#include <array>
#include <optional>
#include <vector>

namespace oor::model
{

// One HeatFluxVectorLoad card: the thermal vector flux from a distant source into the faces of surface elements.
//
// Record: HeatFluxVectorLoad;id;heatFlux;sourceTemperature;directionFrameId;direction1;tableId1;direction2;tableId2;
//     direction3;tableId3;controlNode;<elements: elemId>
// heatFlux (the magnitude) and sourceTemperature (the source temperature) may be blank, directionFrameId is the
// coordinate system of the direction (-1, 0 or a system ID; absent when blank). Each component of the direction is a
// real (0.0 when blank) or, when the field holds an integer, the TableDynamic that gives it as a function of time: `e`
// has the reals and `tid` the tables, 0 where a component is a real. controlNode is the control point (0 when blank).
// The elements are surface elements: single IDs and "a Through b" ranges.
struct HeatFluxVectorLoadCard
{
    base::EntityId id = 0;
    std::optional<double> heatFlux;
    std::optional<double> sourceTemperature;
    std::optional<int> directionFrameId;
    std::array<double, 3> direction = {};
    std::array<base::EntityId, 3> tableId = {};
    base::EntityId controlNode = 0;
    std::vector<ThermalRun> elements;
};

} // namespace oor::model
