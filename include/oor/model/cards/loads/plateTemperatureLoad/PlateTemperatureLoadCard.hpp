#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/loads/ElementRuns.hpp"

#include <limits>
#include <vector>

namespace oor::model
{

// One PlateTemperatureLoad card: the temperature field of plate, membrane and composite elements, as an average
// temperature and a gradient through the thickness.
//
// Record: PlateTemperatureLoad;id;elemId1;meanTemperature;temperatureGradient;temperature1;temperature2;
//     <elements: elemId>
// The list may hold ranges (elemId2;Through;elemId3). The elements are elemId1, then the continuation lines, kept as
// written: single elements and Through ranges, in order. meanTemperature and temperatureGradient are 0.0 when blank.
// temperature1 and temperature2 (the temperatures at the stress points of the property) are NaN when blank: with both
// blank the program computes them from meanTemperature and temperatureGradient.
struct PlateTemperatureLoadCard
{
    static constexpr double BLANK_TEMPERATURE = std::numeric_limits<double>::quiet_NaN();

    base::EntityId id = 0;
    double meanTemperature = 0.0;
    double temperatureGradient = 0.0;
    double temperature1 = BLANK_TEMPERATURE;
    double temperature2 = BLANK_TEMPERATURE;
    std::vector<ElementRun> elements; // the first one is elemId1, a single element
};

} // namespace oor::model
