#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <string>

namespace oor::model
{

// One MonitorIntegratedLoad card: an integrated load monitor point. The loads over the grid points of an AeroComponent
// or AeroComponentUnion (component) are integrated about the point (xCoord, yCoord, zCoord) of the system
// positionFrameId and printed in the system displacementFrameId, for statics, dynamics and static aeroelastic trim. The
// component field says whether it is a structural or an aerodynamic monitor point; a structural and an aerodynamic
// point may have the same entryName, two of the same kind may not (the model knows the kind only once the AeroComponent
// cards are typed, so a repeated entryName is not reported yet).
//
// Record: MonitorIntegratedLoad;entryName;label;outputAxes;component;positionFrameId;xCoord;yCoord;zCoord;
//     displacementFrameId
// In this library's numbering (field 1 is entryName): label is fields 2 to 8, outputAxes field 9, component 10,
// positionFrameId 11, xCoord, yCoord and zCoord 12 to 14, displacementFrameId 15. entryName and component are kept in
// upper case, the label as written; outputAxes is a set of the digits 1 to 6 kept in ascending order; positionFrameId
// defaults to 0 and displacementFrameId to positionFrameId, which is kept resolved and always written.
struct MonitorIntegratedLoadCard
{
    std::string name;            // up to 8 characters
    std::string label;           // up to 56 characters, may be empty
    std::int32_t outputAxes = 0; // the components to monitor: digits 1 to 6, each at most once
    std::string component;       // component: the name of an AeroComponent or AeroComponentUnion entry
    base::EntityId positionFrameId = 0;
    double xCoord = 0.0;
    double yCoord = 0.0;
    double zCoord = 0.0;
    base::EntityId displacementFrameId = 0; // displacementFrameId blank: the system of positionFrameId

    [[nodiscard]] bool operator==(const MonitorIntegratedLoadCard&) const noexcept = default;
};

} // namespace oor::model
