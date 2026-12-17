#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// A trim variable the card fixes: the label of an AeroRigidTrimVariable, AeroControlSurface or AeroController and the
// value it takes.
struct AeroTrimVariable
{
    std::string label;
    double value = 0.0;

    [[nodiscard]] bool operator==(const AeroTrimVariable&) const noexcept = default;
};

// One AeroTrim card: the flight condition of a static aeroelastic trim and the trim variables that are fixed in it.
//
// Record: AeroTrim;id;machNumber;dynamicPressure;label1;trimValue1;label2;trimValue2;equivalentAspectRatio;
//     <variables: label;trimValue>
// The pairs of a label and a value are in fields 4 and 5, 6 and 7, then (equivalentAspectRatio having field 8) from
// field 9 on, four to a continuation line. A variable that no pair names is free: the trim solves for it. The Case
// Control TrimSelection selects the card by its id (shared with the AeroTrim2 cards); the labels name an
// AeroRigidTrimVariable, an AeroControlSurface or an AeroController by their labels (not by their ID), so a renumbering
// does not touch them, and are compared without regard to the case.
//
// machNumber is not negative and not 1.0 (the Doublet-Lattice theory below 1.0, the supersonic lifting-surface theory
// above it), dynamicPressure is positive. equivalentAspectRatio is 1.0 for the elastic trim (blank), 0.0 for the rigid
// trim; the values between have no physical meaning but are allowed.
struct AeroTrimCard
{
    base::EntityId id = 0;
    double machNumber = 0.0;
    double dynamicPressure = 0.0;
    double equivalentAspectRatio = 1.0;
    std::vector<AeroTrimVariable> variables;
};

} // namespace oor::model
