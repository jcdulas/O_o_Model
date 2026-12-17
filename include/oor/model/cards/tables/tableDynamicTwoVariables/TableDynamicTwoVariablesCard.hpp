#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One TableDynamicTwoVariables card: a function f(x, y) of two variables for dynamic loads, given by a TableDynamic,
// TableDynamicShifted, TableDynamicScaled, TableDynamicPolynomial table of y for each of several values of x.
//
// Record: TableDynamicTwoVariables;id;<pairs: x;table>
// The pairs follow each other from field 9, two fields each, over as many continuation lines as needed, and the word
// tableEnd ends the table. The x are ascending; table<i> is the ID of the TableDynamic that gives the function of y at
// xi. Between the xi the function is interpolated linearly.
struct TableDynamicTwoVariablesCard
{
    base::EntityId id = 0;
    std::vector<double> x;              // the first variable, ascending
    std::vector<base::EntityId> tables; // the TableDynamic, TableDynamicShifted, TableDynamicScaled,
                                        // TableDynamicPolynomial that give the function of y at each x
};

} // namespace oor::model
