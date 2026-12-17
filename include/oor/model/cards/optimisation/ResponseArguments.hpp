#pragma once

#include "oor/model/cards/optimisation/DesignGroups.hpp"

#include <array>
#include <optional>
#include <vector>

namespace oor::model
{

// The arguments of a DesignRespCombined or a DesignRespUserRoutine: groups of numbers, each introduced by a keyword on
// its own line, that say what the equation (or the routine) takes as its arguments. The keywords must come in the order
// below, which is also the order of the arguments: the design variables, the constants of the DesignConstants cards,
// the DesignRespStructural responses, the displacements of grid points, the relations, the other DesignRespCombined
// responses.
inline constexpr std::array<GroupKeyword, 12> DESIGN_RESP_COMBINED_GROUPS{{
    {"DesignVar", GroupContent::Integers, "designVarIds"},
    {"DesignConstants", GroupContent::Words, "constantLabels"},
    {"DesignRespStructural", GroupContent::Integers, "responseIds"},
    {"DesignNodes", GroupContent::Components, "nodeIds"},
    {"DesignPropRelationLinear", GroupContent::Integers, "propRelationIds"},
    {"DesignElemRelationLinear", GroupContent::Integers, "elemRelationIds"},
    {"DesignMatRelationLinear", GroupContent::Integers, "matRelationIds"},
    {"DesignPropRelationEquation", GroupContent::Integers, "propRelation2Ids"},
    {"DesignElemRelationEquation", GroupContent::Integers, "elemRelation2Ids"},
    {"DesignMatRelationEquation", GroupContent::Integers, "matRelation2Ids"},
    {"DesignRespCombined", GroupContent::Integers, "combinedResponseIds"},
    {"DesignLoadRelationLinear", GroupContent::Integers, "loadRelationIds"},
}};

// A DesignRespUserRoutine has the same groups and the text of userText after them.
inline constexpr std::array<GroupKeyword, 13> DESIGN_RESP_USER_ROUTINE_GROUPS{{
    {"DesignVar", GroupContent::Integers, "designVarIds"},
    {"DesignConstants", GroupContent::Words, "constantLabels"},
    {"DesignRespStructural", GroupContent::Integers, "responseIds"},
    {"DesignNodes", GroupContent::Components, "nodeIds"},
    {"DesignPropRelationLinear", GroupContent::Integers, "propRelationIds"},
    {"DesignElemRelationLinear", GroupContent::Integers, "elemRelationIds"},
    {"DesignMatRelationLinear", GroupContent::Integers, "matRelationIds"},
    {"DesignPropRelationEquation", GroupContent::Integers, "propRelation2Ids"},
    {"DesignElemRelationEquation", GroupContent::Integers, "elemRelation2Ids"},
    {"DesignMatRelationEquation", GroupContent::Integers, "matRelation2Ids"},
    {"DesignRespCombined", GroupContent::Integers, "combinedResponseIds"},
    {"DesignLoadRelationLinear", GroupContent::Integers, "loadRelationIds"},
    {"UserData", GroupContent::Text, "userText"},
}};

// The problem with the groups of a response card, if there is one: what checkDesignGroups finds, no argument at all (at
// least one group of values must exist), a component other than 1 to 3 in DesignNodes.
[[nodiscard]] std::optional<CardProblem> checkResponseArguments(const std::vector<DesignGroup>& groups,
                                                                std::span<const GroupKeyword> keywords);

// Visits what the groups name: the design variables, the DesignRespStructural and DesignRespCombined responses, the
// relations and the grid points of DesignNodes (the load relations are not typed, and the constants are named by
// label).
void visitResponseArguments(ReferenceVisitor& visitor, std::vector<DesignGroup>& groups);

} // namespace oor::model
