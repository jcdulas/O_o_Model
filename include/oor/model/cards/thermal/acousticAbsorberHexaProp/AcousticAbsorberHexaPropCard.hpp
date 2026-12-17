#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>
#include <string>

namespace oor::model
{

// One AcousticAbsorberHexaProp card: the property of an AcousticAbsorberHexa acoustic absorber element.
//
// Record: AcousticAbsorberHexaProp;id;synthesize;resistanceTableId;reactanceTableId;weightingTableId;reservedValue;
//     cutoffFrequency;damping;stiffness;mass
// synthesize is Yes (blank: damping, stiffness and mass are computed from the tables) or No (they are given).
// resistanceTableId, reactanceTableId and weightingTableId are the TableDynamic of the resistance, the reactance and
// the weighting function (0 when blank; weightingTableId is optional). cutoffFrequency is the cutoff frequency of the
// tables. damping, stiffness and mass are the equivalent damping, stiffness and mass per unit area. Field 6 is a blank
// cell of the layout, but a deck may have a value there: the value, which the solver does not read, is kept as
// `reservedValue` so that the card is written back as it was read.
struct AcousticAbsorberHexaPropCard
{
    base::EntityId id = 0;
    std::string synthesize = "Yes";
    base::EntityId resistanceTableId = 0;
    base::EntityId reactanceTableId = 0;
    base::EntityId weightingTableId = 0;
    std::optional<double> reservedValue;
    std::optional<double> cutoffFrequency;
    std::optional<double> damping;
    std::optional<double> stiffness;
    std::optional<double> mass;
};

} // namespace oor::model
