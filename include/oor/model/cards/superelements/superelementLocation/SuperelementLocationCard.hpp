#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One SuperelementLocation card: where a part superelement is placed, by three of its points and the three points they
// go to.
//
// Record: SuperelementLocation;superelementId;pointA1;pointA2;pointA3;pointB1;pointB2;pointB3
// superelementId is the partitioned superelement to move. pointA1 to pointA3 are three noncolinear grid points or
// GeomPoint cards of that superelement (so they are in its own ID space), pointB1 to pointB3 three points of the main
// Bulk Data the superelement is aligned to: the superelement is rotated and translated so that pointA<i> lands on
// pointB<i>. The pointB<i> must have the same relative locations as the pointA<i>. Three points are needed even if the
// superelement connects to one or two. The card belongs in the main Bulk Data and is a fatal error after a
// [model;SuperelementPart].
struct SuperelementLocationCard
{
    base::EntityId superelementId = 0;
    std::array<base::EntityId, 3> pointsA{}; // three points of superelement superelementId
    std::array<base::EntityId, 3> pointsB{}; // three points of the main Bulk Data

    [[nodiscard]] bool operator==(const SuperelementLocationCard&) const noexcept = default;
};

} // namespace oor::model
