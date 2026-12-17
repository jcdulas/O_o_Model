#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/tables/TableSupport.hpp"

#include <vector>

namespace oor::model
{

// One TableDynamic card: a function y(x) for dynamic loads (of time or of frequency), given by points.
//
// Record: TableDynamic;id;xAxisKind;yAxisKind;<points: x;y>
// The points follow each other from field 9, two fields each, over as many continuation lines as needed, and the word
// tableEnd ends the table. x is ascending or descending; a repeated x makes a jump. Between the points the function is
// linear, in the logarithm of x when xAxisKind is Logarithmic and in the logarithm of y when yAxisKind is Logarithmic,
// and outside it carries on from the two first or the two last points.
//
// A pair that has Skip in a field is not kept: the card does not keep what the program ignores.
struct TableDynamicCard
{
    base::EntityId id = 0;
    TableAxis xAxisKind = TableAxis::Linear;
    TableAxis yAxisKind = TableAxis::Linear;
    std::vector<double> x;
    std::vector<double> y;
};

} // namespace oor::model
