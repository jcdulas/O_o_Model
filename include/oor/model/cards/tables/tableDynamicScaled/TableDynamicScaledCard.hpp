#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One TableDynamicScaled card: a function of (x - abscissaShift) / abscissaScale for dynamic loads, given by points: y
// = yT((x - abscissaShift) / abscissaScale).
//
// Record: TableDynamicScaled;id;abscissaShift;abscissaScale;<points: x;y>
// The points follow each other from field 9, two fields each, over as many continuation lines as needed, and the word
// tableEnd ends the table. x is ascending or descending; a repeated x makes a jump. The function is linear between the
// points and carries on from the two first or the two last points outside. abscissaScale is not zero.
//
// A pair that has Skip in a field is not kept: the card does not keep what the program ignores.
struct TableDynamicScaledCard
{
    base::EntityId id = 0;
    double abscissaShift = 0.0; // the table parameters
    double abscissaScale = 1.0;
    std::vector<double> x;
    std::vector<double> y;
};

} // namespace oor::model
