#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One TableDynamicShifted card: a function of x - abscissaShift for dynamic loads, given by points: y = yT(x -
// abscissaShift).
//
// Record: TableDynamicShifted;id;abscissaShift;<points: x;y>
// The points follow each other from field 9, two fields each, over as many continuation lines as needed, and the word
// tableEnd ends the table. x is ascending or descending; a repeated x makes a jump. The function is linear between the
// points and carries on from the two first or the two last points outside. A blank abscissaShift is 0.0 (the format
// gives no default).
//
// A pair that has Skip in a field is not kept: the card does not keep what the program ignores.
struct TableDynamicShiftedCard
{
    base::EntityId id = 0;
    double abscissaShift = 0.0; // the table parameter: the value of x where the points' own x is 0
    std::vector<double> x;
    std::vector<double> y;
};

} // namespace oor::model
