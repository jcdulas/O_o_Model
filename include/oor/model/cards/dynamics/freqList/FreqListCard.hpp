#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One FreqList card: a set of excitation frequencies listed one by one.
//
// Record: FreqList;id;<frequencies: frequency>
// The frequencies are in cycles per unit time, in the order they are written (the solution sorts them and drops the
// duplicates; the card does not).
struct FreqListCard
{
    base::EntityId id = 0;
    std::vector<double> frequencies;
};

} // namespace oor::model
