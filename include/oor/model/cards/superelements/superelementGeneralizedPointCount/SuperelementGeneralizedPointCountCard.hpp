#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/superelements/SuperelementSupport.hpp"

namespace oor::model
{

// One SuperelementGeneralizedPointCount card: how many scalar points a superelement generates for its dynamic
// reduction.
//
// Record: SuperelementGeneralizedPointCount;superelementId;count
// superelementId is a partitioned superelement, or the word All, which asks for count generalized coordinates in every
// superelement but the residual structure; a card for a superelement overrides the one for All (kept as no number).
// count is the number of scalar points, 0 when blank. The card is only needed to have the solver make the points: the
// generalized coordinates a GeneralizedDofSet, GeneralizedDofSetList or SuperelementGeneralizedDofSet card gives make
// it generate none, and Parameter GeneralizedCount says the same. The card belongs in the main Bulk Data and is ignored
// after a [model;SuperelementPart], and it works only when the deck has part superelements.
struct SuperelementGeneralizedPointCountCard
{
    SuperelementOrAll superelementId; // nothing is All
    base::EntityId count = 0;

    [[nodiscard]] bool operator==(const SuperelementGeneralizedPointCountCard&) const noexcept = default;
};

} // namespace oor::model
