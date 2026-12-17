#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace oor::model
{

// One ContactUserService card: the user-defined contact service of SOL 400: it triggers a user subroutine for a contact
// body, with the integer, real and character data the subroutine reads (the groupName of the file management
// ServiceConnection SERVICE statement names the library). The subroutines the format lists are for ContactBody
// (velocity of rigid surfaces), UFRIC (friction coefficients), SEPFOR and SEPSTR (separation force and stress) and
// UBSQUEAL (brake squeal).
//
// Record: ContactUserService;bodyId;bodyKind;groupName;userRoutineName;<keyed sections>
//   IntegerData;<integerData: integerValue>
//   RealData;<realData: realValue>
//   TextData;<textData: textValue>
// each list on lines of its own, in any order, each at most once.
struct ContactUserServiceCard
{
    base::EntityId bodyId = 0;            // the bodyId of the ContactBody or ContactBodyWithParams
    std::string bodyKind = "ContactBody"; // the neutral name of the body card: ContactBody or ContactBodyWithParams
    std::string groupName;                // the group name of the ServiceConnection statement (at most 8 characters)
    std::string userRoutineName;          // the user subroutine (at most 8 characters)
    std::vector<std::int32_t> integers;   // IntegerData
    std::vector<double> reals;            // RealData
    std::vector<std::string> characters;  // TextData
};

} // namespace oor::model
