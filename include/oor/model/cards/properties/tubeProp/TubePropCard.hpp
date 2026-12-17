#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One TubeProp card: the property of a thin-walled cylindrical tube (Tube2).
//
// Record: TubeProp;id;matId;outerDiameter;thickness;nonStructMass;outerDiameter2
//
// thickness and outerDiameter2 have defaults that depend on outerDiameter (half of it, and outerDiameter), so they are
// stored resolved; `thicknessGiven` and `outerDiameter2Given` say whether the card gave them: a blank one follows
// outerDiameter and is written blank. A zero thickness is a solid circular rod. outerDiameter2, the diameter at the
// second grid point of the Tube2, is used by heat transfer only (a tapered tube).
struct TubePropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    double outerDiameter = 0.0;
    double thickness = 0.0;
    double nonStructMass = 0.0; // nonstructural mass per unit length
    double outerDiameter2 = 0.0;
    bool thicknessGiven = true;      // false when thickness was blank: outerDiameter/2, following outerDiameter
    bool outerDiameter2Given = true; // false when outerDiameter2 was blank: outerDiameter, following outerDiameter
};

} // namespace oor::model
