#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One ModuleMirrorByPoints card: a mirror image of a module in a plane given by three points of the main Bulk Data. The
// move takes effect only when a ModuleMoveSequence names its id, and then in its first id field (a mirror may not
// come after another move in the list, which a card cannot check: the ModuleMoveSequence does not know the kinds of the
// cards it names).
//
// Record: ModuleMirrorByPoints;id;point1;point2;point3
// point1, point2 and point3 are Node or GeomPoint IDs of module 0 that are not collinear. The card can only see that
// the three IDs are different; whether the points are collinear needs their coordinates.
//
// The id is one number of the move kinds (see ModuleTranslationCard): IdSpace::PerCardType in the category
// ModuleMove.
struct ModuleMirrorByPointsCard
{
    base::EntityId id = 0; // the move, referenced by a ModuleMoveSequence
    base::EntityId point1 = 0;
    base::EntityId point2 = 0;
    base::EntityId point3 = 0;
};

} // namespace oor::model
