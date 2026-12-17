#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One TableStressTemperature card: the stress dependent tables of a nonlinear elastic material at several temperatures.
// An IsoMatStressDependent of type NonlinearElastic refers to it, and it refers to the TableStress cards that hold the
// stress-strain curve at each temperature.
//
// Record: TableStressTemperature;id;<pairs: temperature;table>
// The pairs follow each other from field 9, two fields each, over as many continuation lines as needed, and the word
// tableEnd ends the table. The temperatures are ascending.
struct TableStressTemperatureCard
{
    base::EntityId id = 0;
    std::vector<double> temperatures;   // temperature1, temperature2, ...
    std::vector<base::EntityId> tables; // table1, table2, ...: the TableStress of each temperature
};

} // namespace oor::model
