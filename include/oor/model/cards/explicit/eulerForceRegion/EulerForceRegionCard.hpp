#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/EulerRegionType.hpp"

namespace oor::model
{

// One EulerForceRegion card (SOL 700): one Eulerian region (a shape and a material) with the time dependent
// acceleration that acts in it. The cards that share a setId form the set of regions that an EulerBodyForceSet names,
// so the setId is the ID the model files the card under (IdSpace::Group, category EulerRegionSet) and the id is only
// the number of the card. The format says the combination of region and material decides where the
// acceleration is applied and that only part of the Euler domain may be covered.
//
// Record: EulerForceRegion;id;setId;shapeType;shapeId;matId;accelX;accelY;accelZ;level
// One region per card. The descriptions of the format number the region fields (shapeType<i>, shapeId<i>, matId<i>,
// level<i>) and the grid shows the first group only, with nothing after level; the InitialConditionRegion entry of the
// same shape has one region per card and is grouped by the same kind of ID, and the id is called unique. The card
// therefore reads the nine documented fields and refuses a tenth: how a second group would be laid out is not
// documented. The format names the fields shapeType<i> and so on, the card calls them shapeType, shapeId and matId.
// shapeId is what the shapeType says it is: the number of an InitialSurfaceVolume, SphereShape or CylinderShape (the
// category EulerRegionShape), of a ContactBoxRegion (Box) or of an IdList (Elements). matId is the EulerMat the
// acceleration is applied to. accelX, accelY and accelZ are the TableDynamic that give the acceleration in each
// direction over time; all three are required. level is the level indicator of the region (default 0.0): the format
// says the levels of all the regions of one setId must differ, a rule across cards that this card cannot check.
struct EulerForceRegionCard
{
    base::EntityId id = 0;    // the number of the card
    base::EntityId setId = 0; // the set of regions, which an EulerBodyForceSet names
    EulerRegionType type = EulerRegionType::Surface;
    base::EntityId shapeId = 0; // the shape, as shapeType says
    base::EntityId matId = 0;   // an EulerMat
    base::EntityId accelX = 0;  // the TableDynamic of the acceleration in each direction
    base::EntityId accelY = 0;
    base::EntityId accelZ = 0;
    double level = 0.0; // the level indicator of the region
};

} // namespace oor::model
