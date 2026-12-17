#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <string>

namespace oor::model
{

// One OccupantJoint card (SOL 700): the interface to one joint of the dummy of an external occupant model. A joint
// connects two segments and has a local coordinate system on each. The card gives the grid points that span the two
// systems, which SOL 700 uses (with the OccupantSegment cards of the two segments) to overwrite the position of the
// joint that the input file of the occupant model has, and the numbers of the elements it may generate to draw the
// joint in a preprocessor.
//
// Record: OccupantJoint;id;jointName;orientationNode;node1;node2;node3;elemId1;elemId2;elemId3;node4;node5;node6;
//     node7;elemId4;elemId5;elemId6
// ID numbers the card (the format head line calls it loadSetId in the field table). jointName is the name of the joint
// in the first field of a B.3 entry of the occupant input file. orientationNode is the origin of the joint system of
// the segment the joint leaves, node1, node2 and node3 are on its x, y and z axes; node4 to node7 do the same for the
// next segment. The format
//  marks the grid points as required. The elemId<i> are numbers for elements that SOL 700 creates, not elements of
// the deck: they are not references, and the format does not say that they are required, so a blank one is accepted.
struct OccupantJointCard
{
    base::EntityId id = 0;                      // unique among the OccupantJoint cards
    std::string name;                           // the joint in the occupant input file, upper case
    std::array<base::EntityId, 8> grids = {};   // orientationNode to node7: grid points of the model
    std::array<base::EntityId, 6> elemIds = {}; // elemId1 to elemId6: numbers of generated elements, 0 when blank
};

} // namespace oor::model
