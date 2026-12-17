#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <utility>
#include <vector>

namespace oor::model
{

// One ModuleContactCandidates card: the modules that are candidates for the automatic detection of contact across
// modules (Case Control ContactSelection=Automatic in a deck that has modules). The format files it among the node
// entries; it is a contact card. The distance within which two bodies of different modules touch is the DISTANCE of the
// ModuleContactDetectParams.
//
// Record: ModuleContactCandidates;moduleSetId;<pairs: firstModuleId;secondModuleId>
// moduleSetId is in the second field (the first is a blank cell of the layout) and defaults to -1: every module takes
// part. With 0 and no pair no contact is detected across modules, and with a positive number the modules are those of
// the TypedIdList of that number whose kind is Module. Each pair (firstModuleId<i>, secondModuleId<i>) names two
// modules whose bodies are tested against each other. The pairs are optional and may follow any moduleSetId. The module
// numbers are the numbers of the [model;ModuleSection] sections of the deck (parts of the deck, which no card defines):
// they are not references; the TypedIdList is one. The fields of a pair are read in order whatever line they are on, so
// a deck that packs the pairs from field 3 on reads too; the card writes them as the format draws them. Only one
// ModuleContactCandidates is allowed, in module 0.
struct ModuleContactCandidatesCard
{
    // -1: all the modules, 0: none, above: a TypedIdList
    std::int32_t moduleSetId = -1;
    std::vector<std::pair<base::EntityId, base::EntityId>> pairs; // (firstModuleId<i>, secondModuleId<i>)
};

} // namespace oor::model
