#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <string_view>

namespace oor::model
{

// The subroutine of the standard user-defined shear model, which a blank userRoutineName means.
inline constexpr std::string_view USER_SHEAR_MODEL_DEFAULT_ROUTINE_NAME = "ExternalShear";

// One UserShearModel card (SOL 700): a shear model whose modulus is computed by a user subroutine. An EulerMat names it
// in its id field.
//
// Record: UserShearModel;id;groupName;userRoutineName
// groupName is the name that a ServiceConnection statement of the file management section gives to the library of user
// routines (required, no default) and userRoutineName the name of the routine, ExternalShear when blank. The format
// says that only ExternalShear can be used; the card keeps any name of at most eight characters and leaves that rule to
// a check of the model, because the library is the user's. Both words are kept as written, in the case the deck gives
// them (a group may be in lower case). The default userRoutineName is stored resolved and always written. The format
// describes id as a porosity model number, which is a slip of the text: it is the number of a shear model, unique among
// the shear model cards. No other entry of the format has this name.
struct UserShearModelCard
{
    base::EntityId id = 0; // unique among the shear models
    std::string groupName; // the name of the ServiceConnection group, 1 to 8 characters
    std::string userRoutineName = std::string(USER_SHEAR_MODEL_DEFAULT_ROUTINE_NAME);
};

} // namespace oor::model
