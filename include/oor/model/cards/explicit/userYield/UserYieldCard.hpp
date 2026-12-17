#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <string_view>

namespace oor::model
{

// The subroutine a UserYield names when its userRoutineName is blank: the standard user defined yield model.
inline constexpr std::string_view USER_YIELD_DEFAULT_ROUTINE_NAME = "ExternalYield";

// One UserYield card (SOL 700): a yield model that a user subroutine computes. The file management statement
// ServiceConnection SERVICE names the group of the routines; the card gives the group and the routine. The model serves
// Euler elements with shear strength and is named by an EulerMat (the format adds an IsoMat). The yield strength may
// depend on the damage a JohnsonCookFailure or a UserFailureModel (with ExternalFailure2) computes, and on the VOLPLS
// and SOFTE element variables.
//
// Record: UserYield;id;groupName;userRoutineName
// id is the number of the yield model (the field the other yield model cards call yieldModelId). groupName is required
// and userRoutineName is the name of the subroutine (ExternalYield when blank, the one routine the format lists); both
// are names of eight characters at most (checkYieldUserWord). The card does not match userRoutineName against the list:
// a name the solver does not know is its error.
struct UserYieldCard
{
    base::EntityId id = 0; // unique among the yield models
    std::string groupName; // the group of the ServiceConnection statement
    std::string userRoutineName{USER_YIELD_DEFAULT_ROUTINE_NAME};
};

} // namespace oor::model
