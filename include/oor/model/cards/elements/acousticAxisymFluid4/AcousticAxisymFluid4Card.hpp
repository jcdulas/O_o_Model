#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <optional>

namespace oor::model
{

// One AcousticAxisymFluid4 card: an axisymmetric fluid element that connects four fluid points (the fluid of an
// axisymmetric slot or cavity analysis, together with an AcousticSlotControl card).
//
// Record: AcousticAxisymFluid4;id;fluidPointId1;fluidPointId2;fluidPointId3;fluidPointId4;density;bulkModulus
// The points are AcousticSlotFluidPoint fluid points, which no card of the library defines yet: fluidPointId1 to
// fluidPointId4 are plain IDs, neither looked up nor renumbered. They are given around the element, since the plot
// elements the solver generates join the pairs 1-2, 2-3, 3-4 and 4-1. The element has no geometry here and no mass.
//
// id is a positive integer below 100,000,000 and shares the element ID space with every structural and fluid element,
// so the duplicate rule of the element space applies. density is the fluid density (positive) and bulkModulus the bulk
// modulus (not negative; 0.0 is an incompressible fluid); a blank one is given by the defaultDensity or
// defaultBulkModulus field of the AcousticSlotControl card that governs the element, so it is kept blank (nothing) and
// not replaced by a default.
struct AcousticAxisymFluid4Card
{
    base::EntityId id = 0;
    std::array<base::EntityId, 4> fluidPoints =
        {};                            // fluidPointId1 to fluidPointId4: AcousticSlotFluidPoint fluid points, plain IDs
    std::optional<double> density;     // blank: the defaultDensity of the AcousticSlotControl card
    std::optional<double> bulkModulus; // blank: the defaultBulkModulus of the AcousticSlotControl card
};

} // namespace oor::model
