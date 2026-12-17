#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>

namespace oor::model
{

// One MonitorElemLoad card: an internal load monitor point. One output item of one element (a stress, force or strain
// component, named by its NDDL label) is monitored, in the solutions the format lists (101, 103, 108 to 112,
// 144, 146, 200). The component is assumed linear in the displacement vector.
//
// Record: MonitorElemLoad;entryName;label;resultTable;kind;resultItem;elemId
// In this library's numbering (field 1 is entryName): label is fields 2 to 8, resultTable field 9, kind 10, resultItem
// 11, elemId 12. entryName and resultItem are kept in upper case, resultTable and kind (neutral names) and the label as
// written. resultItem is a word, or an integer (kept as the text of the field).
struct MonitorElemLoadCard
{
    std::string name;        // up to 8 characters
    std::string label;       // up to 56 characters, may be empty
    std::string resultTable; // Stress, Force or Strain
    std::string kind;        // the element type, a card name: Bar2, ShellQuad4, ...
    std::string resultItem;  // the NDDL label of the component for that table and element type
    base::EntityId elemId = 0;

    [[nodiscard]] bool operator==(const MonitorElemLoadCard&) const noexcept = default;
};

} // namespace oor::model
