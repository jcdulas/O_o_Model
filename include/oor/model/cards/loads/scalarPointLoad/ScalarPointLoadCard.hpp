#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// The load at one scalar or grid point of a ScalarPointLoad card.
struct PointLoad
{
    base::EntityId node = 0; // scalarPoint<i>: a scalar point, or a grid point (the load acts on its component T1)
    double magnitude = 0.0;  // magnitude<i>

    [[nodiscard]] bool operator==(const PointLoad&) const noexcept = default;
};

// One ScalarPointLoad card: concentrated static loads on scalar or grid points.
//
// Record: ScalarPointLoad;id;<loads: scalarPoint;magnitude>
// One to three loads per card; a card with two or three of them is still one card here, written back as
// it was read.
struct ScalarPointLoadCard
{
    static constexpr std::size_t MAX_LOADS = 3;

    base::EntityId id = 0;
    std::vector<PointLoad> loads;
};

} // namespace oor::model
