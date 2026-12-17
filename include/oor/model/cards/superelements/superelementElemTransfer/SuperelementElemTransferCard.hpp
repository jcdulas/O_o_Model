#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One SuperelementElemTransfer card: elements that a superelement takes from the one downstream of it.
//
// Record: SuperelementElemTransfer;superelementId;<elements: element>
// or, with ranges: SuperelementElemTransfer;superelementId;element1;Through;element2
// The elements are kept as written: single elements and Through ranges, in order. An element connected only to exterior
// points of an upstream superelement is a boundary element, assigned to the downstream one; the card reassigns it
// upstream. When the deck has a [model;SuperelementPart] the card assigns the elements to superelementId whether they
// are boundary elements or not, as SuperelementInteriorNodes does for grid points, and superelementId 0 is then a valid
// number; the card does not know whether the deck has one, so 0 is always accepted. The elements may be plot elements,
// general elements or structural elements. SuperelementElemTransfer belongs in the main Bulk Data and is ignored inside
// a part: the elements are those of the residual structure. superelementId is the number of a superelement the card
// defines (IdSpace::Group).
struct SuperelementElemTransferCard
{
    base::EntityId superelementId = 0;
    std::vector<IdRun> elements;

    [[nodiscard]] bool operator==(const SuperelementElemTransferCard&) const noexcept = default;
};

} // namespace oor::model
