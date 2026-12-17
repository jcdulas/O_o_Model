#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <optional>

namespace oor::model
{

// One AxisymFluid2 card: a fluid element of an axisymmetric fluid model, a thick disk (a body of revolution) whose two
// outer corners are the rings fluidPointId1 and fluidPointId2.
//
// Record: AxisymFluid2;id;fluidPointId1;fluidPointId2;density;bulkModulus
// fluidPointId1 and fluidPointId2 are AxisymFluidRing IDs below 500000 (the AxisymFluidRing card is not typed, so they
// are not references). density, the mass density, and bulkModulus, the bulk modulus (0.0 is an incompressible fluid),
// are blank when the AxisymFluidControl card gives the values: `std::nullopt`.
struct AxisymFluid2Card
{
    static constexpr std::size_t RING_COUNT = 2;

    base::EntityId id = 0;
    std::array<base::EntityId, RING_COUNT> rings = {};
    std::optional<double> density;
    std::optional<double> bulkModulus;
};

} // namespace oor::model
