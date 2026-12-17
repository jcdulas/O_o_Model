#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One ModuleBushing card: a generalized spring-and-damper element whose end points may lie in different modules; the
// rules of the Bushing apply to it.
//
// Record: ModuleBushing;id;propId;nodeA;nodeB;position1;orientationNode;position2;position3;frameId;offsetFraction;
//     offsetFrameId;offset1;offset2;offset3;moduleIdA;moduleIdB;orientationModuleId
// This is the Bushing with the three module fields in the last places of the second line, and it is read as the Bushing
// is: field 5 is an integer (orientationNode) or a real (position1), both can be blank (then the element axis is the
// line from nodeA to nodeB), position2 and position3 count only when position1 is there, nodeB blank is a grounded end,
// a blank propId is the id (stored resolved), frameId blank is kept apart from frameId 0 (the basic system),
// offsetFraction is 0.5 and offsetFrameId -1 when blank. id is above zero and below 100 000 000.
//
// moduleIdA is the module that holds nodeA, moduleIdB the one that holds nodeB, and orientationModuleId the one that
// holds orientationNode, frameId and offsetFrameId (0 when blank: the main Bulk Data; the format gives moduleIdA and
// moduleIdB no default, and a blank field is read as 0 as in the other cards of the family). nodeA and nodeB may be the
// same number when their modules differ, which is what the card is for. Looked up in this model: nodeA when moduleIdA
// is 0, nodeB when moduleIdB is 0, orientationNode, frameId and offsetFrameId when orientationModuleId is 0, and the
// property propId, which the format ties to a BushingProp with no module, so it is a property of the main Bulk Data
// (the element itself must be in module 0). The module numbers are plain integers.
struct ModuleBushingCard
{
    static constexpr base::EntityId NO_FRAME_ID =
        -1; // frameId blank: the element system comes from orientationNode or position
    static constexpr base::EntityId NO_OFFSET_FRAME_ID =
        -1; // offsetFrameId blank or -1: the spring-damper is on the line nodeA-nodeB
    static constexpr double DEFAULT_OFFSET_FRACTION = 0.5;
    static constexpr base::EntityId MAX_ID = 99999999; // the format: id below 100 000 000

    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;

    base::EntityId orientationNode = 0;           // the grid point that gives the orientation vector; 0: none
    std::array<double, 3> orientationVector =
        {}; // position1 position2 position3: the orientation vector; all zero: none

    base::EntityId frameId = NO_FRAME_ID; // NO_FRAME_ID: blank; 0 is the basic system
    double offsetFraction = DEFAULT_OFFSET_FRACTION; // location of the spring-damper along nodeA-nodeB, used when
                                                     // offsetFrameId is NO_OFFSET_FRAME_ID
    base::EntityId offsetFrameId = NO_OFFSET_FRAME_ID;
    std::array<double, 3> offsets = {}; // offset1 offset2 offset3: the spring-damper offset in the system offsetFrameId

    base::EntityId moduleIdA = 0;           // the module of nodeA
    base::EntityId moduleIdB = 0;           // the module of nodeB
    base::EntityId orientationModuleId = 0; // the module of orientationNode, frameId and offsetFrameId

    [[nodiscard]] bool hasVector() const noexcept
    {
        return orientationVector[0] != 0.0 || orientationVector[1] != 0.0 || orientationVector[2] != 0.0;
    }
    [[nodiscard]] bool operator==(const ModuleBushingCard&) const noexcept = default;
};

} // namespace oor::model
