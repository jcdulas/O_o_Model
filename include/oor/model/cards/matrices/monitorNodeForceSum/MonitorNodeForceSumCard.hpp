#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <string>

namespace oor::model
{

// One MonitorNodeForceSum card: an integrated load monitor point that sums selected grid point forces. The forces at
// the grids of the IdList nodeSetId, from the elements of the IdList elementSetId (none when blank) and the loads that
// excludedForces does not exclude, are summed about the point (xCoord, yCoord, zCoord) of the system positionFrameId
// and printed in the system displacementFrameId. The MonitorNodeForceSum is how shear, moment and torque of a cut of a
// structure are read.
//
// Record: MonitorNodeForceSum;entryName;label;outputAxes;nodeSetId;elementSetId;positionFrameId;xCoord;yCoord;zCoord;
//     excludedForces;displacementFrameId
// In this library's numbering (field 1 is entryName): label is fields 2 to 8, outputAxes field 9, nodeSetId 10,
// elementSetId 11, positionFrameId 12, xCoord, yCoord and zCoord 13 to 15, excludedForces 16, displacementFrameId 17.
// entryName is kept in upper case, the label as written; outputAxes is a set of the digits 1 to 6 in ascending order;
// excludedForces is a list of the letters S (constraint forces), M (multipoint constraint forces), A, L or P (applied
// loads), D (matrices and other types) and C (contact forces, SOL 400), upper case, blank for none excluded.
// positionFrameId defaults to 0 and displacementFrameId to positionFrameId, which is kept resolved and always written.
struct MonitorNodeForceSumCard
{
    std::string name;              // up to 8 characters
    std::string label;             // up to 56 characters, may be empty
    std::int32_t outputAxes = 0;   // the components to sum: digits 1 to 6, each at most once
    base::EntityId nodeSetId = 0;  // the IdList that lists the grid points
    base::EntityId elementSet = 0; // the IdList that lists the elements, 0 when blank
    base::EntityId positionFrameId = 0;
    double xCoord = 0.0;
    double yCoord = 0.0;
    double zCoord = 0.0;
    std::string excluded;                   // excludedForces
    base::EntityId displacementFrameId = 0; // displacementFrameId blank: the system of positionFrameId

    [[nodiscard]] bool operator==(const MonitorNodeForceSumCard&) const noexcept = default;
};

} // namespace oor::model
