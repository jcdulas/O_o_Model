#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nodes/ModuleIds.hpp"

#include <vector>

namespace oor::model
{

// One ModuleContactPair card: a contact pair whose touching and touched bodies lie in different modules (SOLs 101, 103
// to 112 and 400): general contact, glued, step glued or permanently glued. The format files it among the node entries;
// it is the multi-module counterpart of the ContactPair (the first fields, the short form and the secondaryList and
// primaryList lists are the same), except that every body is a module and the ID of its ContactBodyWithParams in that
// module.
//
// Record: ModuleContactPair;id;geometricParamsId;physicalParamsId;secondaryModule;secondaryBodyId;primaryModule;
//     primaryBodyId;<keyed sections>
//   Secondary;<secondaryBodies: secondaryListModule;secondaryListBodyId>
//   Primary;<primaryBodies: primaryListModule;primaryListBodyId>
// A list line has its keyword in the first field of the line (a blank on the lines that go on), then three pairs of
// module and ID, then a blank field. The two a common deck are read as drawn: the first leaves physicalParamsId and
// primaryBodyId blank; the second has no short form and both lists. ID is referenced by a ModuleContactTable (or by
// ContactSelection when there is none) and may be 0. geometricParamsId and physicalParamsId are ContactPairGeomParams
// and ContactPairPhysicalParams numbers, blank for the defaults. secondaryBodyId is the short form of one touching body
// and primaryBodyId of one touched body; when secondaryBodyId (primaryBodyId) is blank the secondaryList (primaryList)
// list is required, and the list is ignored when the short form is there: the card keeps both as the deck wrote them. A
// blank module is module 0, the main Bulk Data. The bodies are ContactBodyWithParams cards of the modules; only those
// of the main Bulk Data can be found in the model.
struct ModuleContactPairCard
{
    base::EntityId id = 0;                // referenced by a ModuleContactTable or by ContactSelection; 0 is allowed
    base::EntityId geometricParamsId = 0; // the ContactPairGeomParams of the geometric parameters, 0 when blank
    base::EntityId physicalParamsId = 0;  // the ContactPairPhysicalParams of the physical parameters, 0 when blank
    base::EntityId secondaryModule = 0;   // the module of secondaryBodyId, 0 for the main Bulk Data
    base::EntityId secondaryBodyId = 0;   // the touching body, 0 when blank
    base::EntityId primaryModule = 0;     // the module of primaryBodyId, 0 for the main Bulk Data
    base::EntityId primaryBodyId = 0;     // the touched body, 0 when blank
    std::vector<ModuleId> secondary;      // the secondaryList list: (secondaryListModule<i>, secondaryListBodyId<i>)
    std::vector<ModuleId> primary;        // the primaryList list: (primaryListModule<i>, primaryListBodyId<i>)
};

} // namespace oor::model
