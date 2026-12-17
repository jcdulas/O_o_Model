#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// A non-reference rotor of a SuperelementReferenceRotor and the superelement it is defined in (nonFollowingRotorIds<i>
// and nonFollowingSuperelementIds<i>).
struct RotorInSuperelement
{
    base::EntityId rotorId = 0;
    std::int32_t superelement = 0; // 0: the residual structure

    [[nodiscard]] bool operator==(const RotorInSuperelement&) const noexcept = default;
};

// One SuperelementReferenceRotor card: the reference rotor of the non-reference rotors of any superelement, for a
// complex eigenvalue analysis.
//
// Record: SuperelementReferenceRotor;id;referenceRotorId;referenceSuperelementId;<rotors: nonFollowingRotorId;
//     nonFollowingSuperelementId>
// The pairs of a rotor and its superelement follow each other with no break (the third pair has its rotor in field 8
// and its superelement in field 9, the first of the continuation line: the format draws the second line with the
// superelement of the third pair under the name nonFollowingSuperelementIds2, a misprint). referenceSuperelementId and
// the nonFollowingSuperelementIds<i> are 0 when blank (the residual structure), a default that does not depend on
// another field: they are stored as 0 and written as blanks. id is the number of a RotordynamicParams set that the Case
// Control command RotordynamicParams selects, shared by the cards of the set: it is the card's ID in the group space
// and is not looked up. A rotor is a reference to the rotors of the model only when its superelement is 0: the others
// live in the part of their superelement, which the card does not look into (`visitRotor`). That the same rotor and
// superelement are not on two SuperelementReferenceRotor of one id is a rule between cards that the card does not
// check.
struct SuperelementReferenceRotorCard
{
    base::EntityId id = 0;
    base::EntityId referenceRotorId = 0;
    std::int32_t referenceSuperelementId = 0;
    std::vector<RotorInSuperelement> rotors; // nonFollowingRotorIds<i> and nonFollowingSuperelementIds<i>

    [[nodiscard]] bool operator==(const SuperelementReferenceRotorCard&) const noexcept = default;
};

} // namespace oor::model
