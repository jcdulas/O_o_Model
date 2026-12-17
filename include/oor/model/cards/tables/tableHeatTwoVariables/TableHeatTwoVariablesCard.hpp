#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One TableHeatTwoVariables card: the heat transfer coefficient or the Nusselt number as a function of two variables,
// as a series of TableHeat tables, each for one value of the first variable. A FreeConvectionProp with free convection
// refers to it.
//
// Record: TableHeatTwoVariables;id;<pairs: x;table>
// The pairs follow each other from field 9, two fields each, over as many continuation lines as needed, and the word
// tableEnd ends the table. The values of x are ascending.
struct TableHeatTwoVariablesCard
{
    base::EntityId id = 0;
    std::vector<double> x;              // x1, x2, ...: the values of the first variable
    std::vector<base::EntityId> tables; // table1, table2, ...: the TableHeat of each value
};

} // namespace oor::model
