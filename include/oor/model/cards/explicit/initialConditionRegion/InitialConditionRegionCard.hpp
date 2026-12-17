#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/EulerRegionType.hpp"

namespace oor::model
{

// One InitialConditionRegion card (SOL 700): one Eulerian region (a shape and a material) with the set of initial
// values that its material starts with. The cards that share a groupId form the group of regions that an
// EulerInitialRegions names, so the groupId of field 2 is the ID the model files the card under (IdSpace::Group,
// category EulerInitialRegions) and the id is only the number of the card, as the id of an EulerForceRegion is.
//
// Record: InitialConditionRegion;id;groupId;shapeType;shapeId;matId;valuesId;level
// The format gives two fields the name groupId. The first (field 2) is the group an EulerInitialRegions names; the
// second (field 6, called `tsid2` here, as an EulerRegionProp has an id2) is the InitialConditionValues that holds the
// initial values of this material. shapeType says what shapeId is, as for an EulerForceRegion (the two cards share
// EulerRegionType): the number of an InitialSurfaceVolume, SphereShape or CylinderShape (category EulerRegionShape), of
// a ContactBoxRegion (Box, the contact surface category) or of an IdList (Elements). matId is an EulerMat (0 or blank:
// none) and valuesId an InitialConditionValues (0 or blank: none), and level is the level indicator of this material
// and its initial values (default 0.0). The card has one region: the format draws no second group, and the reader
// refuses a field after level.
struct InitialConditionRegionCard
{
    base::EntityId id = 0;      // the number of the card
    base::EntityId groupId = 0; // the group of regions, which an EulerInitialRegions names
    EulerRegionType type = EulerRegionType::Surface;
    base::EntityId shapeId = 0;  // the shape, as shapeType says
    base::EntityId matId = 0;    // an EulerMat, 0 for none
    base::EntityId valuesId = 0; // an InitialConditionValues with the initial values, 0 for none
    double level = 0.0;          // the level indicator of the region
};

} // namespace oor::model
