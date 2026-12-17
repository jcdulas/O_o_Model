#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/superelements/SuperelementGroups.hpp"
#include "oor/model/cards/superelements/superelementDesignRespCombined/SuperelementDesignRespCombinedCard.hpp"

#include <array>
#include <string>
#include <vector>

namespace oor::model
{

// The groups of a SuperelementDesignRespUserRoutine: those of a SuperelementDesignRespCombined and userData, the text
// of the constants passed to the routine.
inline constexpr std::array<SuperelementGroupKeyword, 11> SUPERELEMENT_DESIGN_RESP_USER_ROUTINE_GROUPS{{
    {"DesignVar", SuperelementGroupContent::Pairs, ReferenceTarget::DesignVariable, "designVarIds"},
    {"DesignConstants", SuperelementGroupContent::Labels, ReferenceTarget::Other, "constantLabels"},
    {"DesignRespStructural", SuperelementGroupContent::Pairs, ReferenceTarget::DesignResponse, "responseIds"},
    {"DesignNodes", SuperelementGroupContent::Nodes, ReferenceTarget::Node, "nodeIds"},
    {"DesignPropRelationLinear", SuperelementGroupContent::Pairs, ReferenceTarget::PropertyRelation, "propRelationIds"},
    {"DesignElemRelationLinear", SuperelementGroupContent::Pairs, ReferenceTarget::ConnectivityRelation,
     "elemRelationIds"},
    {"DesignMatRelationLinear", SuperelementGroupContent::Pairs, ReferenceTarget::MaterialRelation, "matRelationIds"},
    {"DesignPropRelationEquation", SuperelementGroupContent::Pairs, ReferenceTarget::PropertyRelation,
     "propRelation2Ids"},
    {"DesignElemRelationEquation", SuperelementGroupContent::Pairs, ReferenceTarget::ConnectivityRelation,
     "elemRelation2Ids"},
    {"DesignMatRelationEquation", SuperelementGroupContent::Pairs, ReferenceTarget::MaterialRelation,
     "matRelation2Ids"},
    {"UserData", SuperelementGroupContent::Text, ReferenceTarget::Other, "userData"},
}};

// One SuperelementDesignRespUserRoutine card: an external response, computed by a routine of the user from design
// variables, constants and responses of several part superelements, as a DesignRespUserRoutine does for one model.
//
// Record: SuperelementDesignRespUserRoutine;id;entryLabel;groupName;kind;regionId;<keyed sections>
//   DesignVar;<designVariables: superelementId;designVarId>
//   DesignConstants;<constants: superelementId;constantLabel>
//   DesignRespStructural;<responses: superelementId;responseId>
//   DesignNodes;<designNodes: superelementId;nodeId;nodeComponents>
//   DesignPropRelationLinear;<propRelations: superelementId;propRelationId>
//   DesignElemRelationLinear;<elemRelations: superelementId;elemRelationId>
//   DesignMatRelationLinear;<matRelations: superelementId;matRelationId>
//   DesignPropRelationEquation;<propRelations2: superelementId;propRelation2Id>
//   DesignElemRelationEquation;<elemRelations2: superelementId;elemRelation2Id>
//   DesignMatRelationEquation;<matRelations2: superelementId;matRelation2Id>
//   UserData;<userDataLines: userData>
// Apart from the part superelement that leads each item, the card follows the rules of the DesignRespUserRoutine, so
// the fields of the first line are those of DesignRespUserRoutineCard: groupName names the group of external responses
// and kind the response in it. An item may name superelement 0, the residual structure. The card belongs in the main
// Bulk Data and is ignored after a [model;SuperelementPart;n] with n above 0; the DesignRespCombined flag is not
// supported. Its ID is a response number, one of the numbers of DesignRespStructural, DesignRespCombined and
// DesignRespUserRoutine (category DesignResponse, one ID space per card type).
struct SuperelementDesignRespUserRoutineCard
{
    base::EntityId id = 0;
    std::string entryLabel;
    std::string groupName;                 // upper case
    std::string kind;                      // upper case
    base::EntityId regionId = 0;           // 0: blank
    std::vector<SuperelementGroup> groups; // in the order written

    [[nodiscard]] bool operator==(const SuperelementDesignRespUserRoutineCard&) const noexcept = default;
};

} // namespace oor::model
