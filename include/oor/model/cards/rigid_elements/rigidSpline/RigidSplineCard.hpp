#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One RigidSpline card: multipoint constraints that interpolate the displacements of grid points along an elastic beam.
//
// Record: RigidSpline;id;diameterRatio;node1;<points: node;components>
// The points and the components follow each other from field 3 over the continuation lines: node1, then a point and its
// components for each of the others. A blank components<i> means that all six components of node<i> are independent; a
// components<i> that is given names the components that depend on the independent points. node1 and the last point are
// independent, so they have no components field (the last field of the card is a point): their components are 0. D/L is
// the ratio of the diameter of the elastic tube to the sum of the lengths of the segments (greater than 0, 0.1 when
// blank). The rigid elements share the ID space of the elements.
struct RigidSplineCard
{
    base::EntityId id = 0;
    double ratio = 0.1; // D/L
    std::vector<DofPair> points;
};

} // namespace oor::model
