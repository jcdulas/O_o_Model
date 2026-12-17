#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One StaticLoadSequence card: the static load vector a dynamic analysis starts from (selected by the Case Control
// command LoadSequenceSelection).
//
// Record: StaticLoadSequence;id;excitationId;loadId;tableId
// id is the set of StaticLoadSequence cards that LoadSequenceSelection = id picks. excitationId is the excitation set
// the vector is given (the excitationId of a FreqResponseLoadRealImag or FreqResponseLoadAmplitudePhase or
// TransientTableLoad or TransientFormulaLoad); loadId names a set of static loads and tableId a set of temperatures
// (NodeTemperatureLoad, DefaultTemperatureLoad, ...), either may be blank (0 here), both only in a superelement
// analysis.
struct StaticLoadSequenceCard
{
    base::EntityId id = 0;
    base::EntityId excitationId = 0;
    base::EntityId loadId = 0;
    base::EntityId tableId = 0;
};

} // namespace oor::model
