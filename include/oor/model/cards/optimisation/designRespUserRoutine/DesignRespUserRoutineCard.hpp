#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/optimisation/DesignGroups.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One DesignRespUserRoutine card: a response computed by a routine of the user, from design variables, constants and
// other responses.
//
// Record: DesignRespUserRoutine;id;entryLabel;groupName;kind;regionId;<keyed sections>
//   DesignVar;<designVariables: designVarId>
//   DesignConstants;<constants: constantLabel>
//   DesignRespStructural;<responses: responseId>
//   DesignNodes;<nodeComponents: nodeId;nodeComponent>
//   DesignPropRelationLinear;<propRelations: propRelationId>
//   DesignElemRelationLinear;<elemRelations: elemRelationId>
//   DesignMatRelationLinear;<matRelations: matRelationId>
//   DesignPropRelationEquation;<propRelations2: propRelation2Id>
//   DesignElemRelationEquation;<elemRelations2: elemRelation2Id>
//   DesignMatRelationEquation;<matRelations2: matRelation2Id>
//   DesignRespCombined;<combinedResponses: combinedResponseId>
//   DesignLoadRelationLinear;<loadRelations: loadRelationId>
//   UserData;<userData: userText>
// groupName names the group of external responses (the file management ServiceConnection entry that gives the routine)
// and kind the response in that group. The arguments are those of a DesignRespCombined and the text of userText (the
// constants passed to the routine; it may not name another DesignRespUserRoutine).
struct DesignRespUserRoutineCard
{
    base::EntityId id = 0;
    std::string entryLabel;
    std::string groupName;           // upper case
    std::string type;                // upper case
    base::EntityId regionId = 0;     // 0: blank
    std::vector<DesignGroup> groups; // in the order of DESIGN_RESP_USER_ROUTINE_GROUPS
};

} // namespace oor::model
