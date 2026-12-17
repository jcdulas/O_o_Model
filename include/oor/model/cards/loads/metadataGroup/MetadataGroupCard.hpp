#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One MetadataGroup card: entities of one kind added to a named group of the meta data written to the results files (it
// has no effect on the solution).
//
// Record: MetadataGroup;metadataGroupName;id;entityName;<entities: entityId>
// metadataGroupName names the group (up to eight characters) and id is its ID; the group is made of the entities of
// several cards that share the id (a common deck: three cards, for a Beam2, a Bushing and a RigidInterpolation, all of
// the group PILLAR, ID 50). entityName is the name of the kind of entity (up to eight characters: "Beam2",
// "SinglePointConstr", ...) and the entityId<i> are the IDs of entities of that kind, or of sets of them.
struct MetadataGroupCard
{
    std::string groupName;  // metadataGroupName
    base::EntityId id = 0;  // id
    std::string entityName; // entityName
    std::vector<base::EntityId> entities;
};

} // namespace oor::model
