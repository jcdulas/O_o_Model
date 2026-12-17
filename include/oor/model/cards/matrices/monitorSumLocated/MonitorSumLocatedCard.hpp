#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/matrices/MonitorSumTerms.hpp"

#include <string>

namespace oor::model
{

// One MonitorSumLocated card: a new monitor result that is the weighted sum of existing monitor results, with a
// location. The location (positionFrameId, xCoord, yCoord, zCoord) and the output system displacementFrameId are for
// reference only and do not change the sum. Only the force and moment monitor results can be summed
// (AeroMonitorIntegratedLoad, StructMonitorIntegratedLoad and MonitorNodeForceSum).
//
// Record:
//   MonitorSumLocated;entryName;label;positionFrameId;xCoord;yCoord;zCoord;displacementFrameId;<lines: termType;
//     newAxes;termNames;termAxes;termCoefficient;secondTermNames;secondTermAxes;secondTermCoefficient>
//   MonitorSumLocated;entryName;label;positionFrameId;xCoord;yCoord;zCoord;displacementFrameId;<lines: newAxes;
//     termType;termNames;termAxes;termCoefficient;secondTermNames;secondTermAxes;secondTermCoefficient>
// and the alternate layout, whose lines have the termType first and the newAxes<j> second (`MonitorSumTerms.hpp`). In
// this library's numbering (field 1 is entryName): label is fields 2 to 8, positionFrameId, xCoord, yCoord, zCoord and
// displacementFrameId are fields 9 to 13 of the line after the head, and the terms start on the line after that.
// positionFrameId defaults to 0 and displacementFrameId to positionFrameId, which is kept resolved and always written;
// a blank termAxes is the newAxes and a blank termCoefficient is 1.0 as for a MonitorSum.
//
// The location line ends with displacementFrameId: no field of the layout follows it, so the card refuses a value
// beyond displacementFrameId. entryName and the names inside the card name monitor results, not IDs: they are kept in
// upper case and no reference is visited for them. positionFrameId and displacementFrameId are coordinate systems.
struct MonitorSumLocatedCard
{
    std::string name;  // up to 8 characters, upper case
    std::string label; // up to 56 characters, may be empty
    base::EntityId positionFrameId = 0;
    double xCoord = 0.0;
    double yCoord = 0.0;
    double zCoord = 0.0;
    base::EntityId displacementFrameId = 0; // displacementFrameId blank: the system of positionFrameId
    MonitorSumBody body;

    [[nodiscard]] bool operator==(const MonitorSumLocatedCard&) const noexcept = default;
};

} // namespace oor::model
