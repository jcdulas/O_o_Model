#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One ShellTria3Drilling card: a three-node plate element with a drilling rotation.
//
// Record: ShellTria3Drilling;id;propId;node1;node2;node3;materialAngle;matFrameId;offset;thicknessFlag;
//     cornerThickness1;cornerThickness2;cornerThickness3
struct ShellTria3DrillingCard
{
    static constexpr base::EntityId NO_MAT_FRAME_ID = -1;
    static constexpr double NO_THICKNESS = -1.0;

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, 3> nodes = {};

    // format: materialAngle and matFrameId share field 6; a real is an angle in degrees, an integer a coordinate system
    // ID.
    double thetaInDegrees = 0.0;
    base::EntityId matFrameId = NO_MAT_FRAME_ID; // NO_MAT_FRAME_ID: the material direction is given by materialAngle

    double offset = 0.0;
    std::int32_t thicknessFlag = 0;
    // cornerThickness1..T3: thicknesses at the corners; NO_THICKNESS where blank (the ShellProp thickness is used).
    std::array<double, 3> cornerThickness = {NO_THICKNESS, NO_THICKNESS, NO_THICKNESS};

    [[nodiscard]] bool usesMaterialSystem() const noexcept { return matFrameId != NO_MAT_FRAME_ID; }
};

} // namespace oor::model
