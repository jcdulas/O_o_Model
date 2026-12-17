#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"
#include "oor/model/cards/superelements/superelementBulkOptions/SuperelementBulkOptionsCard.hpp"

#include <vector>

namespace oor::model
{

// A connection of a SuperelementConnection: a grid or scalar point of superelement superelementIdA and the point of
// superelementIdB it is joined to, or two Through ranges that join their points one to one (101 Through 110 to 201
// Through 210 joins 101 to 201, 102 to 202, ...).
struct SuperelementConnectionPair
{
    IdRun a; // the points of superelementIdA: one point (first == last) or a Through range
    IdRun b; // the points of superelementIdB, as many as the points of `a`

    [[nodiscard]] bool operator==(const SuperelementConnectionPair&) const noexcept = default;
};

// One SuperelementConnection card: the boundary connection between two superelements, point by point.
//
// Record: SuperelementConnection;superelementIdA;superelementIdB;tolerance;location;<connections: connectionPoint>
// or, with ranges: ...;nodeIdA1;Through;nodeIdA2;nodeIdB1;Through;nodeIdB2
// The connections start on the first continuation line
// (field 9) and run over as many lines as needed; a card that puts the first of them in fields 5 to 8 is read the same,
// and written from field 9. A connection is one pair of points or one pair of Through ranges of the same length, and
// the card keeps them in the order they are written. superelementIdA is a partitioned superelement and superelementIdB
// another one or 0, the residual structure; the points of each side are those of that superelement (a part has its own
// ID space, a list superelement shares the one of the main Bulk Data). tolerance is the location tolerance; 0.0 is the
// default and takes the one of the SuperelementBulkOptions of the superelement, which takes ConnectionTolerance.
// location is Yes (the default: the points must be within tolerance of each other) or No (connected wherever they are).
// The card belongs in the main Bulk Data and is a fatal error after a [model;SuperelementPart].
struct SuperelementConnectionCard
{
    base::EntityId superelementIdA = 0;
    base::EntityId superelementIdB = 0; // 0 is the residual structure
    double tolerance = 0.0;
    SuperelementBulkOptionsLocation location = SuperelementBulkOptionsLocation::Yes;
    std::vector<SuperelementConnectionPair> pairs;

    [[nodiscard]] bool operator==(const SuperelementConnectionCard&) const noexcept = default;
};

} // namespace oor::model
