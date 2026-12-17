#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/thermal/ThermalRuns.hpp"

#include <vector>

namespace oor::model
{

// One RadiationToSpace card: the radiation to space from surface element faces.
//
// Record: RadiationToSpace;ambientNode;ambientViewFactor;controlNode;<elements: elemId>
// or with ranges: ... elemId1 "Through" elemId2 "By" increment. ambientNode is the ambient point (a black body at its
// own temperature), ambientViewFactor the view factor between the faces and the ambient point, controlNode the control
// point (0 when blank). The elements are surface elements: single IDs and ranges. A RadiationToSpace has no ID of its
// own.
struct RadiationToSpaceCard
{
    base::EntityId ambientNode = 0;
    double ambientViewFactor = 0.0;
    base::EntityId controlNode = 0;
    std::vector<ThermalRun> elements;
};

} // namespace oor::model
