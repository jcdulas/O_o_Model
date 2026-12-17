#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/matrices/MonitorSumTerms.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace oor::model
{

// A monitor result that a MonitorSumTotal adds: its kind and its entryName.
struct MonitorSumTotalMember
{
    MonitorResultType type = MonitorResultType::AeroPoint;
    std::string name; // upper case

    [[nodiscard]] bool operator==(const MonitorSumTotalMember&) const noexcept = default;
};

// One MonitorSumTotal card: a new monitor result that is the sum of existing force and moment monitor results
// (AeroMonitorIntegratedLoad, StructMonitorIntegratedLoad and MonitorNodeForceSum) with the moments transferred to the
// point (xCoord, yCoord, zCoord) of the system positionFrameId (the sum of the partial rigid body vectors of the
// monitor points). The sum fills the components outputAxes of the new result in the system displacementFrameId.
//
// Record: MonitorSumTotal;entryName;label;outputAxes;positionFrameId;xCoord;yCoord;zCoord;displacementFrameId;
//     <keyed sections>
//   AeroMonitorIntegratedLoad;<members: memberName>
//   StructMonitorIntegratedLoad;<members: memberName>
//   MonitorNodeForceSum;<members: memberName>
// In this library's numbering (field 1 is entryName): label is fields 2 to 8, outputAxes, positionFrameId, xCoord,
// yCoord, zCoord and displacementFrameId are fields 9 to 14 of the line after the head, and each line after that holds
// a memberType in its first field and up to seven names in the others. A line whose memberType is blank goes on with
// the type above it (the format draws no such line, but a type that has more than seven names needs one). The card
// keeps the members in one list in the order of the lines; the members of one type in a row are written under one
// memberType, seven to a line. positionFrameId defaults to 0 and displacementFrameId to positionFrameId, which is kept
// resolved and always written.
//
// A class word (AeroMonitorIntegratedLoad, MonitorNodeForceSum, ...) in a name field is read as the name of a monitor
// point, as the of these cards; no reference is visited for a name, and entryName is kept in upper case.
// positionFrameId and displacementFrameId are coordinate systems.
struct MonitorSumTotalCard
{
    std::string entryName;       // up to 8 characters, upper case
    std::string label;           // up to 56 characters, may be empty
    std::int32_t outputAxes = 0; // the components of the new result: digits 1 to 6, each at most once
    base::EntityId positionFrameId = 0;
    double xCoord = 0.0;
    double yCoord = 0.0;
    double zCoord = 0.0;
    base::EntityId displacementFrameId = 0; // displacementFrameId blank: the system of positionFrameId
    std::vector<MonitorSumTotalMember> members;

    [[nodiscard]] bool operator==(const MonitorSumTotalCard&) const noexcept = default;
};

} // namespace oor::model
