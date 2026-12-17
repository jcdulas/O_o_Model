#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One TableStress card: a function y(x) for stress dependent material properties (the stress-strain curve of an
// IsoMatStressDependent, the creep parameters of a CreepMat, the test data of a HyperelasticPolynomialMat), given by
// points.
//
// Record: TableStress;id;kind;<points: x;y>
// The points follow each other from field 9, two fields each, over as many continuation lines as needed, and the word
// tableEnd ends the table. x is ascending or descending; a repeated x makes a jump (not between the two first or the
// two last points). Between the points the function is linear, and outside it carries on from the two first or the two
// last points. kind is 1 or 2 (blank is 1): the kind of stress-strain curve in SOL 400 (1 total strain, 2 plastic
// strain).
//
// A pair that has Skip in a field is not kept: the card does not keep what the program ignores.
struct TableStressCard
{
    base::EntityId id = 0;
    int kind = 1;
    std::vector<double> x;
    std::vector<double> y;
};

} // namespace oor::model
