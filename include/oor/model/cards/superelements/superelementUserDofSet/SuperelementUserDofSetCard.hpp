#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One SuperelementUserDofSet card: degrees of freedom of a superelement in a set the user names.
//
// Record: SuperelementUserDofSet;superelementId;setName;node1;components1;node2;components2;node3;components3;
//     <pairs: node;components>
// and, for more than three points, the pairs ID components on the continuation lines, four to a line (field 9 on).
// superelementId is the superelement, and the points are those of that superelement (its part, when the deck has one).
// setName is one to four characters, the name of one of the sets of the Degree-of-Freedom Sets table or the new name a
// DofSetRenames gives it (the solution sequences 0 to 200 should use U1 to U6), or the word ZERO followed by a set
// name, which takes the degrees of freedom out of that set; it is kept in upper case. node<i> is a grid or scalar
// point, components<i> the digits of its components as one number (0 for a scalar point). The card has no ID of its
// own.
struct SuperelementUserDofSetCard
{
    base::EntityId superelementId = 0;
    std::string setName;
    std::vector<DofPair> dofs;

    [[nodiscard]] bool operator==(const SuperelementUserDofSetCard&) const noexcept = default;
};

} // namespace oor::model
