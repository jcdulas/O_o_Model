#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One DesignConstr card: the bounds of one response, in a set of design constraints.
//
// Record: DesignConstr;constraintSetId;responseId;lowerAllowable;lowerAllowableTableId;upperAllowable;
//     upperAllowableTableId;lowFrequency;highFrequency
// A bound is a number, or (written as an integer) the number of a TableDynamic that gives it as a function of
// frequency, for the frequency responses; the card then keeps the table in lowerAllowableTableId or
// upperAllowableTableId and the number stays at its default. lowerAllowable and upperAllowable are the bounds, -1.0E20
// and 1.0E20 when blank, and lowFrequency and highFrequency the range of frequencies the bounds apply to. The set
// constraintSetId is selected by SubcaseDesignConstrSelection or GlobalDesignConstrSelection, or named by a
// DesignConstrUnion; a response appears in it once.
struct DesignConstrCard
{
    static constexpr double NO_LOWER_BOUND = -1.0e20;
    static constexpr double NO_UPPER_BOUND = 1.0e20;
    static constexpr double NO_HIGH_FREQUENCY = 1.0e20;

    base::EntityId constraintSetId = 0; // the set of constraints (shared by the cards of the set)
    base::EntityId responseId =
        0; // the DesignRespStructural, DesignRespCombined or DesignRespUserRoutine that is bounded
    double lowerAllowable = NO_LOWER_BOUND;
    base::EntityId lowerAllowableTableId = 0; // a TableDynamic of lower bounds, instead of lowerAllowable
    double upperAllowable = NO_UPPER_BOUND;
    base::EntityId upperAllowableTableId = 0; // a TableDynamic of upper bounds, instead of upperAllowable
    double lowFrequency = 0.0;
    double highFrequency = NO_HIGH_FREQUENCY;
};

} // namespace oor::model
