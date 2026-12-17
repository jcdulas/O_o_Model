#pragma once

#include <string>
#include <vector>

namespace oor::model
{

// One ModuleEntryExclusion card: the Bulk Data entries of a primary module that a secondary (copied) module ignores.
//
// Record: ModuleEntryExclusion;<entries: entry>
// The entries are in fields 1, 2, 3, ... on as many lines as it takes. Each entry is the neutral name of a card type
// (SinglePointConstr, PointForceLoad, ...), kept as written. Excluding Node is a fatal error for the solver (grid
// points can be neither ignored nor replaced) and the card refuses it. The card belongs in the Bulk Data section of the
// secondary module: a `[model;ModuleSection]` section, which is a part of the deck; the reader keeps the card
// wherever it stands. A card names no ID of the model.
struct ModuleEntryExclusionCard
{
    std::vector<std::string> entries; // entry1, entry2, ...: names of Bulk Data entries, at least one

    [[nodiscard]] bool operator==(const ModuleEntryExclusionCard&) const noexcept = default;
};

} // namespace oor::model
