#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One ContactBodyMove card: the movement of bodies in contact in a load case (SOLs 101 and 400): the rigid bodies are
// moved until they touch the deformable ones, or the contact of some bodies is released.
//
// Record: ContactBodyMove;id;moveKind;<bodies: bodyId>
struct ContactBodyMoveCard
{
    base::EntityId id = 0;             // the Case Control ContactSelection or ContactBodyMove ID; 0 is the load case 0
    std::string moveKind = "Approach"; // Approach, SuperelementReleasedDofs or Synchronous
    // the bodies to release (SuperelementReleasedDofs only; blank for the other two types)
    std::vector<base::EntityId> bodies;
};

} // namespace oor::model
