#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One ContactNodeRegion card: a contact region made of a list of grid points. The format has two entries with
// this name:
//
//  - SOLs 101, 103 to 112, 200 and 400: a contact region of the node-to-segment method, secondary only. Layout
//    ContactNodeRegion  id  bodyParamsId  dimension  nodeId1  nodeId2  nodeId3  Through  nodeId4  By  nodeId5 ...  A
//    ContactPair names it by its id.
//  - SOL 700: a "cloud" of grid points for the secondary body of a ContactTable, or for RigidMeshConnection,
//    SpotweldJoinPairs or RigidWall. Layout ContactNodeRegion  id nodeId1 nodeId2 ... (Through and By as above), and
//    the grid
//                                                              points start in field 2.
//
// The two layouts have no keyword to tell them apart: field 3 is dimension (blank, 2D or 3D) in the first and a grid
// point in the second, so the card is read as the SOL 700 form when field 3 is a number. A SOL 700 card of a single
// grid point has a blank field 3 and reads as the first form.
struct ContactNodeRegionCard
{
    base::EntityId id = 0; // id (SOLs 101 and 400) or frameId (SOL 700)
    // the ContactBodyParams of the body parameters; 0 when blank; 0 in the SOL 700 form
    base::EntityId bodyParamsId = 0;
    std::string dimension = "ThreeDimensional"; // 2D or 3D; "3D" in the SOL 700 form
    bool sol700 = false;                        // the SOL 700 layout
    std::vector<ContactRun> grids;              // the grid points, single or in ranges
};

} // namespace oor::model
