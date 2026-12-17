#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AxisymConeSector card: a sector of a conical shell.
//
// Record: AxisymConeSector;id;ringId;radius;phiAngle1;phiAngle2
// ID is the number of the sector. It must be unique among the AxisymConePoint, AxisymConeRing and AxisymConeSector
// numbers: the card is filed under it with an ID space per card type, and `superelement.axisym-cone-sector-ring` checks
// it against the AxisymConeRing and AxisymConePoint cards, which share the node ID space. ringId is the number of the
// AxisymConeRing ring the sector belongs to (a node reference). radius is the effective radius and phiAngle1 and
// phiAngle2 the azimuthal limits of the sector in degrees, all reals the card requires. The card is allowed only when
// the deck has an AxisymConeControl card ( `compat.axisymmetric-flag-card`).
struct AxisymConeSectorCard
{
    base::EntityId id = 0;
    base::EntityId ringId = 0;
    double radius = 0.0;
    double phiAngle1 = 0.0;
    double phiAngle2 = 0.0;

    [[nodiscard]] bool operator==(const AxisymConeSectorCard&) const noexcept = default;
};

} // namespace oor::model
