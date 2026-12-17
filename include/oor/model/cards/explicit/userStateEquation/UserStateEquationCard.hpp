#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>
#include <string>
#include <string_view>

namespace oor::model
{

// The subroutine of the standard user-defined equation of state, which a blank userRoutineName means.
inline constexpr std::string_view USER_STATE_EQUATION_DEFAULT_ROUTINE_NAME = "ExternalStateEquation";

// One UserStateEquation card (SOL 700): an equation of state computed by a user subroutine. An EulerMat names it in its
// id field.
//
// Record: UserStateEquation;id;groupName;userRoutineName;viscosity
// groupName is the name that a ServiceConnection statement of the file management section gives to the library of user
// routines (required, no default) and userRoutineName the name of the routine, ExternalStateEquation when blank: the
// format lists that standard routine as the only name and nothing in the card refuses another one (the library is the
// user's), so the card keeps any name of at most eight characters. Both are kept as written, in the case the deck gives
// them. The default userRoutineName is stored resolved and always written. viscosity is the dynamic viscosity; blank
// means no viscosity, and the positive range the format gives it is read as not negative, so that a zero (also no
// viscosity) is accepted. No other entry of the format
//  has this name.
struct UserStateEquationCard
{
    base::EntityId id = 0; // unique among the equations of state
    std::string groupName; // the name of the ServiceConnection group, 1 to 8 characters
    std::string userRoutineName = std::string(USER_STATE_EQUATION_DEFAULT_ROUTINE_NAME);
    std::optional<double> viscosity; // dynamic viscosity, not negative; blank is no viscosity
};

} // namespace oor::model
