#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <string_view>

namespace oor::model
{

// The subroutine a UserFailureModel names when its userRoutineName is blank: the standard user defined failure.
inline constexpr std::string_view USER_FAILURE_MODEL_DEFAULT_ROUTINE_NAME = "ExternalFailure";

// One UserFailureModel card (SOL 700): a failure model that a user subroutine computes. The file management statement
// ServiceConnection names the group of the routines; the card gives the group and the routine. The model is
// named by an EulerMat (the format adds an IsoMat and an OrthoMat3DNonlinear). The routines the format lists are
// ExternalFailure (standard), ExternalFailure1 (alternative 1, with OrthoMat3DNonlinear only) and ExternalFailure2
// (alternative 2, which keeps a damage variable between 0 and 1 and serves the multi-material Euler solver with
// strength only); the Lagrangian materials use ExternalFailure and ExternalFailure1.
//
// Record: UserFailureModel;id;groupName;userRoutineName
// id is the number of the failure model (the format calls it a unique output number). groupName is required and
// userRoutineName is the name of the subroutine (ExternalFailure when blank); both are names of eight characters at
// most (checkYieldUserWord). The card does not match userRoutineName against the list nor against the material that
// names the model: those are rules of the model.
struct UserFailureModelCard
{
    base::EntityId id = 0; // unique among the failure models
    std::string groupName; // the group of the ServiceConnection statement
    std::string userRoutineName{USER_FAILURE_MODEL_DEFAULT_ROUTINE_NAME};
};

} // namespace oor::model
