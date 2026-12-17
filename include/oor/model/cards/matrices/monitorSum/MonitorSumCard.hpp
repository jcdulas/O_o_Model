#pragma once

#include "oor/model/cards/matrices/MonitorSumTerms.hpp"

#include <string>

namespace oor::model
{

// One MonitorSum card: a new monitor result that is the weighted sum of existing monitor results (the SOLs that have
// monitor points: 101, 103, 108, 109, 111, 112, 144, 146, 200 and 400). The result for the components newAxes<j> is the
// sum over the terms of COEFij times the components AXESij of the monitor result NAMEij; a MonitorSum whose NAMEs are
// its own entryName scales that monitor result.
//
// Record:
//   MonitorSum;entryName;label;<lines: termType;newAxes;termNames;termAxes;termCoefficient;secondTermNames;
//     secondTermAxes;secondTermCoefficient>
//   MonitorSum;entryName;label;<lines: newAxes;termType;termNames;termAxes;termCoefficient;secondTermNames;
//     secondTermAxes;secondTermCoefficient>
// In this library's numbering (field 1 is entryName) label is fields 2 to 8 and every line after the head has eight
// fields from field 9 on; `MonitorSumTerms.hpp` says what each of them holds. The first layout is told from the
// alternate one by its first field, a number (newAxes1) or a word (the termType). The format says a termAxes that is
// blank is the newAxes<j> and a blank termCoefficient is 1.0; both are stored resolved.
//
// entryName and the names inside the card are monitor results that other entries name by name (a monitor point, a
// MonitorSum, a MonitorSumLocated or a MonitorSumTotal), so they are kept in upper case and matched without regard to
// the case, and no reference is visited: a name is not an ID. A rule between cards can look each NAMEij up among the
// monitor points of the model and the MonitorSum, MonitorSumLocated and MonitorSumTotal of the deck (a deck may keep
// them in a part); the card cannot.
struct MonitorSumCard
{
    std::string name;  // up to 8 characters, upper case
    std::string label; // up to 56 characters, may be empty
    MonitorSumBody body;

    [[nodiscard]] bool operator==(const MonitorSumCard&) const noexcept = default;
};

} // namespace oor::model
