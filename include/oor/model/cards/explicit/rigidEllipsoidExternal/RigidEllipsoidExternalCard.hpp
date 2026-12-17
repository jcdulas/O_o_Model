#pragma once

#include <string>

namespace oor::model
{

// One RigidEllipsoidExternal card (SOL 700): the external definition of a rigid ellipsoid, whose properties and motion
// come from another program. The only program the format names is an external occupant model, and then the
// ellipsoidName is the name of one of its segments. The ellipsoid is what the contact cards (contactMethod=RELLIPS of a
// ContactTable or ContactPairGeomParams, a ContactEllipsoidList list of names) and the output requests refer to by
// name.
//
// Record: RigidEllipsoidExternal;ellipsoidName;programName
// nothing says what it holds: the card refuses any field after programName). ellipsoidName is a word of up to eight
// characters, programName the name of the external program; both are required. The card has no number: it is found by
// its ellipsoidName, as a monitor point is.
struct RigidEllipsoidExternalCard
{
    std::string name;        // the ellipsoid, upper case
    std::string programName; // the external program, upper case
};

} // namespace oor::model
