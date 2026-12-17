#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One HeatSurfaceSide card: a boundary condition surface element that is one side of a heat conduction element.
//
// Record: HeatSurfaceSide;id;conductionElemId;sideCode;frontViewId;backViewId;frontRadiationPropId;
//     backRadiationPropId
// conductionElemId is the conduction element and sideCode (1 to 6) the side of it (the numbering of the format: the
// faces of the solid elements, side 1 the top of a shell, 2 to 5 its edges, 6 its bottom, the sides of a line element).
// A blank ViewFactorFace or RadiationProp number is 0 (the format lets HeatSurfaceDefaults give a default;
// HeatSurfaceDefaults is not typed).
struct HeatSurfaceSideCard
{
    base::EntityId id = 0;
    base::EntityId conductionElemId = 0;
    int sideCode = 1;
    base::EntityId frontViewId = 0;
    base::EntityId backViewId = 0;
    base::EntityId frontRadiationPropId = 0;
    base::EntityId backRadiationPropId = 0;
};

} // namespace oor::model
