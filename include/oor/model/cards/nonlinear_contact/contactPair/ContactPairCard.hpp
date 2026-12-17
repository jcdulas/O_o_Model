#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One ContactPair card: a contact pair (SOLs 101, 103 to 112, 200, 400 and 700): the bodies that touch (secondary, the
// "touching" bodies) and the bodies they touch (primary), with the parameter sets of the pair.
//
// Record: ContactPair;id;geomParamsId;physicalParamsId;secondaryBodyId;primaryBodyId;<keyed sections>
//   Secondary;<secondaryBodies: secondaryBody>
//   Primary;<primaryBodies: primaryBody>
// secondaryBodyId and primaryBodyId are the short form of one secondary and one primary body; the secondaryList and
// Primary lists are for several, and are ignored when the short field is there.
struct ContactPairCard
{
    // referenced by a ContactPairList or by the ContactSelection command; 0 is the load case 0
    base::EntityId id = 0;
    // the ContactPairGeomParams of the geometric parameters; 0 when blank (defaults)
    base::EntityId geomParamsId = 0;
    // the ContactPairPhysicalParams of the physical parameters; 0 when blank (defaults)
    base::EntityId physicalParamsId = 0;
    // the touching body (ContactBodyWithParams, ContactFaceRegion or ContactNodeRegion); 0 when blank
    base::EntityId secondaryBodyId = 0;
    base::EntityId primaryBodyId = 0; // the touched body (ContactBodyWithParams or ContactFaceRegion); 0 when blank
    std::vector<base::EntityId> secondaryBodies; // the secondaryList list; a 0 stands for "all the elements" (SOL 700)
    std::vector<base::EntityId> primaryBodies;   // the Primary list
};

} // namespace oor::model
