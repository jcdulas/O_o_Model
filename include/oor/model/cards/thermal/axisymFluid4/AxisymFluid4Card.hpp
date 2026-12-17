#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <optional>

namespace oor::model
{

// One AxisymFluid4 card: a fluid element of an axisymmetric fluid model, a body of revolution whose outer corners are
// the rings fluidPointId1 to fluidPointId4.
//
// Record: AxisymFluid4;id;fluidPointId1;fluidPointId2;fluidPointId3;fluidPointId4;density;bulkModulus
// fluidPointId1 to fluidPointId4 are AxisymFluidRing IDs below 500000 (the AxisymFluidRing card is not typed, so they
// are not references). density, the mass density, and bulkModulus, the bulk modulus (0.0 is an incompressible fluid),
// are blank when the AxisymFluidControl card gives the values: `std::nullopt`.
struct AxisymFluid4Card
{
    static constexpr std::size_t RING_COUNT = 4;

    base::EntityId id = 0;
    std::array<base::EntityId, RING_COUNT> rings = {};
    std::optional<double> density;
    std::optional<double> bulkModulus;
};

} // namespace oor::model
