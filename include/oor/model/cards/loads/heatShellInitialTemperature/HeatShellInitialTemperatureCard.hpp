#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace oor::model
{

// The temperature of one grid point of a heat shell element, and where in the thickness it acts.
struct HeatShellInitialTemperaturePoint
{
    base::EntityId node = 0; // node<i>: a grid point of a heat shell element
    std::int32_t components =
        1; // components<i>: the digits 1 (top), 2 (bottom), 3 (middle) in ascending order; 1 when blank
    double temperature = 0.0; // temperature<i>

    [[nodiscard]] bool operator==(const HeatShellInitialTemperaturePoint&) const noexcept = default;
};

// One HeatShellInitialTemperature card (SOL 400): the initial temperature of the grid points of heat shell elements
// (those of a ShellPropNonlinear heat transfer property) with a linear or quadratic temperature distribution across the
// thickness. It complements the NodeTemperatureLoad card, which only gives the temperature of the top points.
//
// Record: HeatShellInitialTemperature;id;node1;components1;temperature1;node2;components2;temperature2
// The format draws two points on the line and no continuation, so a card holds one or two points, written back as it
// was read. components<i> is a set of the digits 1, 2 and 3 with no blank (1 is the top, 2 the bottom, 3 the middle), 1
// when blank (`LoadClosureSupport.hpp`). node<i> and temperature<i> are required. id is a temperature set: the
// TemperatureSelection(InitialTemperature) and InitialConditionSelection Case Control commands select it, like the
// NodeTemperatureLoad and DefaultTemperatureLoad cards.
struct HeatShellInitialTemperatureCard
{
    static constexpr std::size_t MAX_POINTS = 2;

    base::EntityId id = 0;
    std::vector<HeatShellInitialTemperaturePoint> points;
};

} // namespace oor::model
