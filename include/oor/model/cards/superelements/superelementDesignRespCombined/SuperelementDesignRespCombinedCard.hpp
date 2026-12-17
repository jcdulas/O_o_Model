#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/superelements/SuperelementGroups.hpp"

#include <array>
#include <string>
#include <vector>

namespace oor::model
{

// The groups of a SuperelementDesignRespCombined and a SuperelementDesignRespUserRoutine are those of a
// DesignRespCombined and a DesignRespUserRoutine (the SuperelementDesignRespUserRoutine adds userData), each item led
// by the part superelement that holds what it names, in the order of the format. DesignConstants names constants of a
// DesignConstants or DesignFieldConstants and names no card. The DesignRespCombined flag is not supported.
inline constexpr std::array<SuperelementGroupKeyword, 10> SUPERELEMENT_DESIGN_RESP_COMBINED_GROUPS{{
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
}};

// One SuperelementDesignRespCombined card: a response computed from design variables, constants and responses of
// several part superelements, by a DesignEquation equation or by a function, as a DesignRespCombined does for one
// model.
//
// Record: SuperelementDesignRespCombined;id;entryLabel;equationId;function;regionId;methodName;constant1;constant2;
//     constant3;<keyed sections>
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
// Apart from the part superelement that leads each item, the card follows the rules of the DesignRespCombined, so the
// fields of the first line are those of DesignRespCombinedCard: equationId is the number of a DesignEquation of the
// main Bulk Data, or function the name of a function, and methodName and constant1 to constant3 belong to BetaFunction
// and MatchedResponses. The defaults of the constants are those of this format for constant1 (100.0) and constant2
// (0.005), and the 10.0 of the DesignRespCombined for constant3. An item may name superelement 0, the residual
// structure. The DesignNodes of a common deck reads `10 14 0 1`, which is not a whole number of triples: the card reads
// triples (the superelement, the grid point and the translation 1 to 3). The card belongs in the main Bulk Data and is
// ignored after a [model;SuperelementPart;n] with n above 0. Its ID is a response number, one of the numbers of
// DesignRespStructural, DesignRespCombined and DesignRespUserRoutine (category DesignResponse, one ID space per card
// type).
struct SuperelementDesignRespCombinedCard
{
    static constexpr double DEFAULT_CONSTANT1 = 100.0;
    static constexpr double DEFAULT_CONSTANT2 = 0.005;
    static constexpr double DEFAULT_CONSTANT3 = 10.0;

    base::EntityId id = 0;
    std::string entryLabel;
    base::EntityId equationId = 0; // the DesignEquation, or 0 when a function is named
    std::string function;          // upper case; empty when an equation is named
    base::EntityId regionId = 0;   // 0: blank
    std::string methodName;        // upper case, empty when blank
    double constant1 = DEFAULT_CONSTANT1;
    double constant2 = DEFAULT_CONSTANT2;
    double constant3 = DEFAULT_CONSTANT3;
    std::vector<SuperelementGroup> groups; // in the order written

    [[nodiscard]] bool operator==(const SuperelementDesignRespCombinedCard&) const noexcept = default;
};

} // namespace oor::model
