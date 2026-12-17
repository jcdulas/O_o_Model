#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One PlotLine2 card: a dummy line element that is only drawn on plots.
//
// Record: PlotLine2;id;node1;node2;id2;node3;node4
//
// node1 and node2 are two different grid points. The format puts one element on a card; a deck may put a second one
// in fields 5 to 7 (id node1 node2 again): each one is a card of its own here.
struct PlotLine2Card
{
    base::EntityId id = 0;
    base::EntityId node1 = 0;
    base::EntityId node2 = 0;
};

} // namespace oor::model
