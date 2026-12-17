#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One ContactEllipsoidList card: a list of ellipsoid names for the contact of SOL 700 (the ellipsoids of the occupant
// dummies).
//
// Record: ContactEllipsoidList;id;<ellipsoidNames: ellipsoidName>
struct ContactEllipsoidListCard
{
    base::EntityId id = 0;                   // id: unique among the contact surfaces
    std::vector<std::string> ellipsoidNames; // the ellipsoid names, as given
};

} // namespace oor::model
