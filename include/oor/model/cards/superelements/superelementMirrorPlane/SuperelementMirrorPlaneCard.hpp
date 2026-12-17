#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One SuperelementMirrorPlane card: the mirror plane of a part superelement, by three points.
//
// Record: SuperelementMirrorPlane;superelementId;plane;point1;point2;point3
// superelementId is the partitioned superelement to mirror. The second field is the flag plane, the only one the format
// has: the plane is defined by three noncolinear points (written as the word plane, which the card always writes).
// point1 to point3 are Node or GeomPoint cards of the main Bulk Data (the grids or points are defined in the main Bulk
// Data, not in a part). The card belongs in the main Bulk Data and is a fatal error after a [model;SuperelementPart]. A
// Mirror superelement (SuperelementBulkOptions) needs one.
struct SuperelementMirrorPlaneCard
{
    base::EntityId superelementId = 0;
    std::array<base::EntityId, 3> points{}; // point1 to point3

    [[nodiscard]] bool operator==(const SuperelementMirrorPlaneCard&) const noexcept = default;
};

} // namespace oor::model
