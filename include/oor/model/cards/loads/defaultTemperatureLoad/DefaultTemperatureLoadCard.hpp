#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One default temperature of a DefaultTemperatureLoad card: the temperature of every grid point of temperature set id
// that no NodeTemperatureLoad card gives a temperature.
//
// Record: DefaultTemperatureLoad;id1;temperature1;id2;temperature2;id3;temperature3;id4;temperature4
// A card holds one to four such pairs, each for a set of its own: the pairs are separate objects here, one row each,
// and are written as cards of their own.
struct DefaultTemperatureLoadCard
{
    base::EntityId id = 0;
    double temperature = 0.0;
};

} // namespace oor::model
