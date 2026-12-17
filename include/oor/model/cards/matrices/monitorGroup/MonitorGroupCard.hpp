#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace oor::model
{

// The monitorClass words of a monitor group member: the kinds of monitor point (the aerodynamic and structural
// integrated loads and average displacements) and the two monitor point cards, by their neutral names (the format
// writes them in a short or a long spelling; the record writes the neutral name). A word that starts with A is an
// aerodynamic monitor point, the others are structural.
inline constexpr std::array<std::string_view, 6> MONITOR_GROUP_CLASS_WORDS{
    "AeroMonitorIntegratedLoad", "AeroMonitorDisplacement", "StructMonitorIntegratedLoad",
    "StructMonitorDisplacement", "MonitorElemLoad",         "MonitorNodeForceSum"};

// One monitor point of a group: its memberName and monitorClass and the optional realAttribute, integerAttribute and
// textAttribute values the format provides for the display of the monitor data (labels of XY plots).
struct MonitorGroupMember
{
    std::string name;                    // memberNames<i>: a monitor point of the model, upper case
    std::string monitorClass;            // monitorClass<i>, one of MONITOR_GROUP_CLASS_WORDS (as written if it is none)
    std::optional<double> real;          // realAttribute<i>
    std::optional<std::int32_t> integer; // integerAttribute<i>
    std::string text;                    // textAttribute<i>: up to 32 characters, may be empty

    [[nodiscard]] bool operator==(const MonitorGroupMember&) const noexcept = default;
};

// One MonitorGroup card: a collection of monitor points that is available to the postprocessing. It produces no output
// on its own.
//
// Record: MonitorGroup;groupName;label;<members: memberName;monitorClass;realAttribute;integerAttribute;
//     textAttribute>
// In this library's numbering (field 1 is groupName): label is fields 2 to 8 and each member is one line from field 9
// on: memberName in its first field, monitorClass in the second, realAttribute, integerAttribute and textAttribute in
// the third to the eighth (textAttribute takes the last four). groupName is the name of the group and the
// memberNames<i> name monitor points (a MonitorIntegratedLoad, MonitorElemLoad, MonitorNodeForceSum,
// MonitorDisplacement, or a monitor result a MonitorSum adds): they are names, not IDs, kept in upper case and matched
// without regard to the case; a rule between cards can look them up (a deck may keep a monitor point in a part), the
// card cannot. The aerodynamic and the structural monitor points cannot be mixed in a group: the card refuses it. The
// format asks the label to be unique across the MonitorGroup cards, a rule between cards.
struct MonitorGroupCard
{
    std::string groupName; // groupName: up to 8 characters, upper case
    std::string label;     // up to 56 characters, may be empty
    std::vector<MonitorGroupMember> members;

    [[nodiscard]] bool operator==(const MonitorGroupCard&) const noexcept = default;
};

} // namespace oor::model
