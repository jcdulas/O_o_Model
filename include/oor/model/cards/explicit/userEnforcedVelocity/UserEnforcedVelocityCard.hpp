#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace oor::model
{

// One UserEnforcedVelocity card (SOL 700): enforced velocities at grid points that a user subroutine computes. The file
// management statement ServiceConnection gives the group a name and the library of routines it holds. No other entry of
// the format
//  has this name.
//
// Record: UserEnforcedVelocity;setId;groupName;userRoutineName;<nodes: node>
// setId is the number of a set of loads: a TransientTableLoad of type 2 (velocity) names it as its excitationId and
// leaves its tableId blank. The card also gives each UserEnforcedVelocity its own groupName (two cards cannot share a
// group name, which a check of the whole model could verify). groupName is required and userRoutineName is
// ExternalVelocity when blank (the routine for velocities on grid points, the only one the format lists); both are
// names of at most eight characters, kept in capitals. The grid points are IDs, a run "a Through b" and "a Through b By
// n" (ContactRuns: a run is kept as a run, written on one line as the format asks, and goes upwards). A grid point that
// does not exist inside a Through run is skipped, and the points must be given (the format marks them required). The
// fields between userRoutineName and the list are blank.
struct UserEnforcedVelocityCard
{
    static constexpr std::string_view DEFAULT_ROUTINE_NAME = "ExternalVelocity";

    base::EntityId setId = 0; // the set of loads, shared by the cards of the set
    std::string groupName;
    std::string userRoutineName{DEFAULT_ROUTINE_NAME};
    std::vector<ContactRun> grids;
};

} // namespace oor::model
