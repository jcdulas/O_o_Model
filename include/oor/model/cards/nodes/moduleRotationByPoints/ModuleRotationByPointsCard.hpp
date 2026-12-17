#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One ModuleRotationByPoints card: a rotation of a module about an axis given by two points of the main Bulk Data,
// optionally turning about a reference point. The move takes effect only when a ModuleMoveSequence names its id.
//
// Record: ModuleRotationByPoints;id;referenceNode;startNode;endNode;magnitude
// IDS and endNode are the Node or GeomPoint IDs of the start and the end of the rotation vector (the axis);
// referenceNode is the point the module turns about, and a blank or a zero means that the module turns about the vector
// from IDS to endNode itself. magnitude is the angle in degrees, any real but zero (a rotation by nothing is not a
// move); it has no default, so the card requires it. All the points are in module 0. The card refuses an IDS and an
// endNode that are the same point (the format does not say it, but an axis between a point and itself has no
// direction).
//
// The id is one number of the move kinds (see ModuleTranslationCard): IdSpace::PerCardType in the category
// ModuleMove.
struct ModuleRotationByPointsCard
{
    base::EntityId id = 0;            // the move, referenced by a ModuleMoveSequence
    base::EntityId referenceNode = 0; // the reference point of the rotation, 0 when blank
    base::EntityId startNode = 0;     // the point where the rotation vector starts
    base::EntityId endNode = 0;       // the point where it ends
    double magnitude = 0.0;           // the angle in degrees, never zero
};

} // namespace oor::model
