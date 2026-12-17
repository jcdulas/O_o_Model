#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <string>

namespace oor::model
{

// One MonitorDisplacement card: a displacement monitor point. A virtual point at (xCoord, yCoord, zCoord) of the system
// positionFrameId moves as the weighted average of the grid points of an AeroComponent or AeroComponentUnion
// (component), as the dependent point of a virtual RigidInterpolation would (sampledComponents are the components of
// the grids that are sampled). The displacement is printed in the system displacementFrameId. Like a
// MonitorIntegratedLoad it is structural or aerodynamic by its component, and a structural and an aerodynamic point may
// share an entryName (not reported yet: the AeroComponent cards are typed).
//
// Record: MonitorDisplacement;entryName;label;outputAxes;component;positionFrameId;xCoord;yCoord;zCoord;
//     displacementFrameId;sampledComponents
// In this library's numbering (field 1 is entryName): label is fields 2 to 8, outputAxes field 9, component 10,
// positionFrameId 11, xCoord, yCoord and zCoord 12 to 14, displacementFrameId 15, sampledComponents 16. entryName and
// component are kept in upper case, the label as written; outputAxes and sampledComponents are sets of the digits 1 to
// 6 in ascending order. positionFrameId defaults to 0, displacementFrameId to positionFrameId (kept resolved and always
// written) and sampledComponents to 123.
struct MonitorDisplacementCard
{
    static constexpr std::int32_t DEFAULT_SAMPLED_COMPONENTS = 123;

    std::string name;            // up to 8 characters
    std::string label;           // up to 56 characters, may be empty
    std::int32_t outputAxes = 0; // the components to monitor: digits 1 to 6, each at most once
    std::string component;       // component: the name of an AeroComponent or AeroComponentUnion entry
    base::EntityId positionFrameId = 0;
    double xCoord = 0.0;
    double yCoord = 0.0;
    double zCoord = 0.0;
    base::EntityId displacementFrameId = 0; // displacementFrameId blank: the system of positionFrameId
    std::int32_t sampledComponents = DEFAULT_SAMPLED_COMPONENTS; // the components of the grids that define the point

    [[nodiscard]] bool operator==(const MonitorDisplacementCard&) const noexcept = default;
};

} // namespace oor::model
