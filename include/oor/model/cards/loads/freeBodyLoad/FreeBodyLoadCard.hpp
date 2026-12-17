#pragma once

#include <string>

namespace oor::model
{

// One FreeBodyLoad card: an equilibrated free-body applied load case. It gives the load case a name and says which
// subsystem (a FreeBodyLoadSubcase) the free-body loads are taken on.
//
// Record: FreeBodyLoad;name;subsystemName;label
// In this library's numbering (field 1 is name): subsystemName is field 2 and the label is fields 9 to 16, the
// second line. Fields 3 to 8 of the first line are not used and must be blank.
//
// A load case is named, not numbered (IdSpace::None, category Other): the name is the key of the card
// (`model.freeBodyLoad["WINGLD"]`), is unique among the FreeBodyLoad cards (a repeat is reported when the deck is
// read) and is what the Case Control names. The FreeBodyLoadSubcase field names a FreeBodyLoadSubcase card by its
// names. A name is not an ID: both names are kept as the deck wrote them and are matched without regard to the case,
// and no reference resolves them (the check `load.free-body-subsystem` looks the subsystemName up). Each name is
// one to sixteen characters (the format gives no length: see FreeBodySupport.hpp).
struct FreeBodyLoadCard
{
    std::string name;          // the name of the load case
    std::string subsystemName; // the names of the FreeBodyLoadSubcase card that defines the subsystem
    std::string label;         // up to 64 characters, may be empty

    [[nodiscard]] bool operator==(const FreeBodyLoadCard&) const noexcept = default;
};

} // namespace oor::model
