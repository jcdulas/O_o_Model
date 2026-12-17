#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One ModuleMirrorPlane card: a mirror image of a module (a primary or a secondary, copied one) in a plane given by
// three points of the main Bulk Data. It is the form of the mirror that names the module directly, where a
// ModuleMirrorByPoints is a move that a ModuleMoveSequence lists (the two cards have the same three points).
//
// Record: ModuleMirrorPlane;id;point1;point2;point3
// id is the number of the module, a plain integer (a [model;ModuleSection] section is not a card of the model). point1,
// point2 and point3 are Node or GeomPoint IDs of module 0 that are not collinear: the card can only see that the three
// IDs differ. The format puts the card in the main Bulk Data only, a rule of the deck.
//
// One ModuleMirrorPlane per module: the id is unique per card type (IdSpace::PerCardType, category Other).
struct ModuleMirrorPlaneCard
{
    base::EntityId id = 0; // the module that is mirrored
    base::EntityId point1 = 0;
    base::EntityId point2 = 0;
    base::EntityId point3 = 0;
};

} // namespace oor::model
