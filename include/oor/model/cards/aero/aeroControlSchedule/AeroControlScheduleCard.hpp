#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AeroControlSchedule card: the schedule of a control surface, its deflection as a function of the Mach number and
// the angle of attack, for a trim.
//
// Record: AeroControlSchedule;id;controlSurfaceId;angleOfAttackListId;machListId;scheduleListId
// controlSurfaceId is the ID of the AeroControlSurface card the schedule is attached to (not its label).
// angleOfAttackListId and machListId are AeroFactorList cards that list the angles of attack (in radians) and the Mach
// numbers at which the schedule is given; scheduleListId is the AeroFactorList of the deflections in radians, required.
// The deflections are a table with the angles of attack varying fastest: the first angleOfAttackCount numbers belong to
// the first Mach number, and so on. When angleOfAttackListId is blank the scheduleListId list is a schedule over Mach
// numbers only, and when machListId is blank over angles of attack only, so the two cannot both be blank. That a list
// has two numbers at least, and that scheduleListId has the right count, are rules between cards.
//
// The Case Control AeroControlSchedule selects the card by its id (ReferenceTarget::ControlSchedule). The
// AeroControlSurface of controlSurfaceId must not also be fixed by an AeroTrimLink or an AeroTrim of the same subcase
// (a check between cards).
struct AeroControlScheduleCard
{
    base::EntityId id = 0;
    base::EntityId controlSurfaceId = 0;
    base::EntityId angleOfAttackListId = 0; // 0 when blank: no schedule over the angle of attack
    base::EntityId machListId = 0;          // 0 when blank: no schedule over the Mach number
    base::EntityId scheduleListId = 0;

    [[nodiscard]] bool operator==(const AeroControlScheduleCard&) const noexcept = default;
};

} // namespace oor::model
