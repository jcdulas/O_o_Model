#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cmath>
#include <limits>
#include <string>

namespace oor::model
{

// One Fastener card: a fastener between two surface patches.
//
// Record: Fastener;id;propId;kind;patchIdA;patchIdB;spotNode;nodeA;nodeB;locationX;locationY;locationZ
//
// kind is "Property" (patchIdA and patchIdB are the IDs of two ShellProp or CompProp properties that define the
// patches) or "Elements" (they are the IDs of two shell elements). spotNode is the grid point that locates the
// fastener, nodeA and nodeB the piercing points on the two patches; all three may be blank (0). locationX, locationY
// and locationZ locate the fastener in the basic system and are required when neither spotNode nor nodeA is given: they
// are all given or all blank (`location` is NaN, NaN, NaN then).
struct FastenerCard
{
    static constexpr double NO_COORDINATE = std::numeric_limits<double>::quiet_NaN();

    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    std::string kind = "Property";
    base::EntityId patchIdA = 0;
    base::EntityId patchIdB = 0;
    base::EntityId spotNode = 0;
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;
    std::array<double, 3> location = {NO_COORDINATE, NO_COORDINATE, NO_COORDINATE}; // locationX locationY locationZ

    [[nodiscard]] bool hasLocation() const noexcept
    {
        return !std::isnan(location[0]) || !std::isnan(location[1]) || !std::isnan(location[2]);
    }
};

} // namespace oor::model
