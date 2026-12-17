#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace oor::model
{

// One AcousticSlot4 card: a four-point slot element of the acoustic cavity analysis (an evenly spaced radial slot that
// solves the wave equation in two dimensions). It needs an AcousticSlotControl card in the deck: a rule between cards,
// not checked here.
//
// Record: AcousticSlot4;id;slotPoint1;slotPoint2;slotPoint3;slotPoint4;density;bulkModulus;slotCount
//
// The four points are AcousticSlotSurfacePoint slot points, which no card of the library defines yet: they share the
// node ID space, so they are visited as nodes (the reference stays unresolved until a card of that type exists). The
// element makes four plot elements, slotPoint1 to slotPoint2, slotPoint2 to slotPoint3, slotPoint3 to slotPoint4 and
// slotPoint4 to slotPoint1.
//
// id is a positive integer below 100,000,000, in the element ID space shared by the structural and the fluid elements.
// density is the fluid density (positive), bulkModulus the bulk modulus (not negative: 0.0 is an incompressible fluid)
// and slotCount the number of slots in the circumferential direction (not negative: 0 generates no matrices). A blank
// one is given by the defaultDensity, defaultBulkModulus or defaultSlotCount field of the AcousticSlotControl card,
// which only the model can tell, so a blank field is nothing here and not a default.
struct AcousticSlot4Card
{
    static constexpr std::size_t NODE_COUNT = 4;

    base::EntityId id = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {}; // slotPoint1 to slotPoint4
    std::optional<double> density;                     // blank: the defaultDensity of the AcousticSlotControl
    std::optional<double> bulkModulus;                 // blank: the defaultBulkModulus of the AcousticSlotControl
    std::optional<std::int32_t> slotCount;             // blank: the defaultSlotCount of the AcousticSlotControl
};

} // namespace oor::model
