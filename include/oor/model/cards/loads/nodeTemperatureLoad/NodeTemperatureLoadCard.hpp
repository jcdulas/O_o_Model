#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// The temperature at one grid point.
struct NodeTemperature
{
    base::EntityId node = 0;  // node<i>
    double temperature = 0.0; // temperature<i>

    [[nodiscard]] bool operator==(const NodeTemperature&) const noexcept = default;
};

// One NodeTemperatureLoad card: the temperatures of some grid points.
//
// Record: NodeTemperatureLoad;id;<points: node;temperature>
// The format allows one to three points on a card (the id is shared by as many NodeTemperatureLoad cards as
// needed). This library reads and writes the pairs one after the other from field 2 on, as many as the card has, over
// continuation lines if it has more than three.
struct NodeTemperatureLoadCard
{
    base::EntityId id = 0;
    std::vector<NodeTemperature> points;
};

} // namespace oor::model
