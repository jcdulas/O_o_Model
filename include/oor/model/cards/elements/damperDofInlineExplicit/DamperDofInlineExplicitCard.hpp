#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/elements/sol700_scalar/ScalarFollow.hpp"

#include <cstdint>

namespace oor::model
{

// One DamperDofInlineExplicit card: the scalar damper of SOL 700 that holds its own damping (no property), with the
// coordinate system its direction is given in.
//
// Record: DamperDofInlineExplicit;id;damping;node1;components1;node2;components2;frameId;follow
// It is the DamperDofInline plus the two fields of the continuation line. damping is a real with no default: the card
// needs it. node1 and node2 are grid points or scalar points, 0 (or blank) is a grounded end. Each of components1 and
// components2 is 0 (a scalar point, ground) or the digits 1 to 6 each at most once: the format prints the range 0 to 6
// and then allows up to six distinct digits, so both are read, in ascending order like every set of components.
// coordinate system is the coordinate system the degree of freedom (components1, components2) is defined in (0 or
// blank: none given). follow is blank or coordinate system.
struct DamperDofInlineExplicitCard
{
    base::EntityId id = 0;
    double damping = 0.0; // damping
    base::EntityId node1 = 0;
    std::int32_t components1 = 0;
    base::EntityId node2 = 0;
    std::int32_t components2 = 0;
    base::EntityId frameId = 0; // 0: no coordinate system given
    ScalarFollow follow = ScalarFollow::Fixed;
};

} // namespace oor::model
