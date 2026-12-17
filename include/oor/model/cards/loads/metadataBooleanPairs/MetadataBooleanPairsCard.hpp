#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// A Boolean name and value pair of a meta data group.
struct MetadataBooleanPairsPair
{
    std::string name;   // entryName<i>: up to 8 characters, as written
    bool value = false; // entryValue<i>: True or False

    [[nodiscard]] bool operator==(const MetadataBooleanPairsPair&) const noexcept = default;
};

// One MetadataBooleanPairs card: Boolean name and value pairs associated with a meta data group (the MetadataGroup
// cards of its metadataGroupId). It has no effect on the solution.
//
// Record: MetadataBooleanPairs;metadataGroupId;<pairs: entryName;entryValue>
// In this library's numbering (field 1 is metadataGroupId) field 2 is blank and the pairs follow from field 3, two
// fields to a pair and going on over the continuation lines (the third pair is fields 7 and 8, the fourth fields 9 and
// 10 of the first continuation line). A pair whose two fields are blank is padding. The only values are the words True
// and False, in any case; the card keeps the Boolean and writes the word in upper case. At least one pair is required.
// metadataGroupId is the ID of the group: the card is one of the cards that share it (IdSpace::Group, category Other)
// and the ID is a reference to the MetadataGroup cards of the group (`MetadataGroup`), which a renumbering of the
// groups follows. The names are meta data and kept as written.
struct MetadataBooleanPairsCard
{
    base::EntityId metadataGroupId = 0;
    std::vector<MetadataBooleanPairsPair> pairs;

    [[nodiscard]] bool operator==(const MetadataBooleanPairsCard&) const noexcept = default;
};

} // namespace oor::model
