#pragma once

#include <string>
#include <vector>

namespace oor::model
{

// One renaming of a degree-of-freedom set: the default name the solver gives it and the name the deck wants.
struct DofSetRenamesRename
{
    std::string oldName; // oldName<i>: one of the default set names (U1 to U6 are the ones the format recommends)
    std::string newName; // newName<i>: the new name

    [[nodiscard]] bool operator==(const DofSetRenamesRename&) const noexcept = default;
};

// One DofSetRenames card: new names for the degree-of-freedom sets.
//
// Record: DofSetRenames;oldName1;newName1;oldName2;newName2;oldName3;newName3;oldName4;newName4
// From one to four pairs on a card, all in the first line; each name is one to four characters. The names are kept in
// upper case (the deck is case-insensitive). The format asks that the newName<i> be unique among all the set names and
// that the oldName<i> be set names of its table of degree-of-freedom sets (never PA or permanentConstraints, which the
// solver refuses): the card checks that its own newName<i> are distinct, and leaves the rest, which depends on the
// table of sets, to the solver. The card has no ID (IdSpace::None); the format says it must be repeated in the Bulk
// Data of every restart.
struct DofSetRenamesCard
{
    std::vector<DofSetRenamesRename> renames;

    [[nodiscard]] bool operator==(const DofSetRenamesCard&) const noexcept = default;
};

} // namespace oor::model
