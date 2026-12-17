#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <vector>

namespace oor::model
{

// One ReferenceRotor card: the reference rotor of the non-reference rotors of the residual structure, for a complex
// eigenvalue analysis.
//
// Record: ReferenceRotor;id;referenceRotorId;<nonFollowingRotors: nonFollowingRotorId>
// id is the number of a RotordynamicParams set that the Case Control command RotordynamicParams selects: several cards
// share it, so it is the ID of the card in the group space, and it is not looked up (no card of the library is "a
// RotordynamicParams set"). The rotors, referenceRotorId and the NFROTIDs, are in the residual structure, so all of
// them are rotors of the model (ReferenceTarget::Rotor). The non-reference rotors are single IDs and ascending "a
// Through b [By n]" ranges (the `ContactRun` of the contact cards: a range stores its increment resolved, 1 when By is
// left out).
struct ReferenceRotorCard
{
    base::EntityId id = 0;
    base::EntityId referenceRotorId = 0;
    std::vector<ContactRun> rotors; // nonFollowingRotorId<i>

    [[nodiscard]] bool operator==(const ReferenceRotorCard&) const noexcept = default;
};

} // namespace oor::model
