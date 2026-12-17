#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One ShearPanelProp card: the property of a shear panel (ShearPanel4).
//
// Record: ShearPanelProp;id;matId;thickness;nonStructMass;extensionalFactor1;extensionalFactor2
//
// extensionalFactor1 and extensionalFactor2 are the effectiveness factors for the extensional stiffness along the edges
// 1-2 and 3-4, and 2-3 and 1-4 (0.0, the default, gives the panel no extensional stiffness).
struct ShearPanelPropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    double thickness = 0.0;
    double nonStructMass = 0.0; // nonstructural mass per unit area
    double extensionalFactor1 = 0.0;
    double extensionalFactor2 = 0.0;
};

} // namespace oor::model
