#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"

namespace oor::model
{

// One InitialSurfaceVolume card (SOL 700): an initialization surface, a closed volume (made of the segments of a
// ContactElemSurface) that an EulerInitialRegions region or an EulerForceRegion region uses to give initial conditions
// to the Eulerian elements inside or outside it. It is not a coupling, contact or rigid surface and cannot be used as
// one.
//
// Record: InitialSurfaceVolume;id;surfaceId;cover;reverseNormals;checkNormals
// id numbers the shape: the id of an InitialConditionRegion or EulerForceRegion of type Surface names it, and so do the
// other shapes of the same family (SphereShape, CylinderShape), which share the category EulerRegionShape. surfaceId is
// the ContactElemSurface that holds the segments. cover says which side of the closed volume gets the initial
// conditions: the format lists Inside (the default) and Outside only, although the keyword of EulerLagrangeCoupling has
// a third word, None, which the shared CoverSide enumeration also holds: the check refuses it here. reverseNormals On
// (the default) turns the segment normals around where needed so that they all point the same way and enclose a
// positive volume; checkNormals On (the default) only verifies that. The format adds that reverseNormals = On sets
// checkNormals to On by itself: the card keeps the checkNormals it was given (Off with reverseNormals On is not an
// error) and the solver applies the rule.
struct InitialSurfaceVolumeCard
{
    base::EntityId id = 0;        // unique among the shapes of an Euler region
    base::EntityId surfaceId = 0; // a ContactElemSurface
    CoverSide cover = CoverSide::Inside;
    Switch reverse = Switch::On;
    Switch check = Switch::On;
};

} // namespace oor::model
