#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One MonitorChordNormalCoeffs card: a monitor point of the stripwise normal force and pitching moment coefficients of
// the chordwise strips of AeroLiftingPanel panels (flutter and aeroelastic response). A strip is made of the boxes of
// an AeroLiftingPanel along a span station; strips that continue one another across panels are one strip.
//
// Record: MonitorChordNormalCoeffs;entryName;label;momentChordFraction;<aeroPanelIds: aeroPanelId>
// In this library's numbering (field 1 is entryName): label is fields 2 to 8, momentChordFraction field 9 and the
// CAERIDs fields 10 and on (the list goes on over the next fields and lines). entryName is kept in upper case, the
// label as written. momentChordFraction is the fractional chord position the moment is taken about, from 0.0 to 1.0,
// and the quarter chord (0.25) when blank. The first aeroPanelIds may be the word All, which stands for every strip:
// the card then holds no ID, and an ID after All is refused (the format does not say what it would mean). The first
// aeroPanelIds is in the third column of the second line, after momentChordFraction in the second, and
// momentChordFraction may be blank. The monitor point has no numeric ID (IdSpace::None): it is found by its entryName,
// which the format says is unique.
struct MonitorChordNormalCoeffsCard
{
    std::string name;  // up to 8 characters
    std::string label; // up to 56 characters, may be empty
    double momentChordFraction = 0.25;
    bool allStrips = false;                   // aeroPanelIds1 is the word All
    std::vector<base::EntityId> aeroPanelIds; // AeroLiftingPanel elements; empty when allStrips

    [[nodiscard]] bool operator==(const MonitorChordNormalCoeffsCard&) const noexcept = default;
};

} // namespace oor::model
