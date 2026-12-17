#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One (rotorId<i>, hybridDampingId) pair of a RotorHybridDamping: the hybrid damping a rotor takes.
struct RotorHybridPair
{
    base::EntityId rotorId = 0;
    base::EntityId hybridDampingId = 0;

    [[nodiscard]] bool operator==(const RotorHybridPair&) const noexcept = default;
};

// One RotorHybridDamping card (hybrid damping for rotors): any number of pairs of a rotor and the HybridDamping that
// gives its hybrid modal damping.
//
// Record: RotorHybridDamping;<pairs: rotorId;hybridDampingId>
// The pairs are written one after the other, four to a line; both numbers of a pair are required. The rotorId names a
// rotor of the model (a RotorLineNodes, RotorModel3D, RotorAxisym or RotorSuperelement: ReferenceTarget::Rotor); the
// solver ignores a rotor that no deck card defines, and the reference is reported as unresolved all the same. The
// hybridDampingId must exist. The card has no ID of its own (IdSpace::None) and a deck may have several.
struct RotorHybridDampingCard
{
    std::vector<RotorHybridPair> pairs;

    [[nodiscard]] bool operator==(const RotorHybridDampingCard&) const noexcept = default;
};

} // namespace oor::model
