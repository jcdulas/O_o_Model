#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>
#include <utility>
#include <vector>

namespace oor::model
{

// The direction field of an AccelFieldLoad: along which axis of the coordinate system the scale factor of the load
// varies.
enum class AccelFieldLoadDirection : std::uint8_t
{
    X,
    Y,
    Z
};
inline constexpr std::array<std::string_view, 3> ACCEL_FIELD_DIRECTION_WORDS{"XDirection", "YDirection", "ZDirection"};

// One AccelFieldLoad card: a static acceleration load that varies over the model. The acceleration of a grid point is
// the vector (directionX, directionY, directionZ) times a factor that is interpolated, along the direction axis of
// coordinate system frameId, in the table of (location<i>, acceleration<i>) pairs; a grid point beyond the table takes
// the first or the last value. The load does not act on the mass of scalar points.
//
// Record: AccelFieldLoad;id;frameId;directionX;directionY;directionZ;direction;<points: location;acceleration>
// id is a load set ID shared by the cards of the set (it may not be the id of any other load entry, which the
// validation of load sets can check). frameId defaults to the basic system (0). The N fields default to 0.0 and not all
// of them may be zero. direction is XDirection, YDirection or ZDirection, and at least two pairs are required; the
// format does not say that the locations must increase, so the card does not check it. A dynamic load may name the id
// through a StaticLoadSequence or the excitationId of a transient or frequency response load, as for any load.
struct AccelFieldLoadCard
{
    base::EntityId id = 0;
    base::EntityId frameId = 0; // 0 is the basic coordinate system
    double directionX = 0.0;    // the acceleration vector, at least one component is not zero
    double directionY = 0.0;
    double directionZ = 0.0;
    AccelFieldLoadDirection direction = AccelFieldLoadDirection::X;
    std::vector<std::pair<double, double>> points; // (location<i>, acceleration<i>), at least two
};

} // namespace oor::model
