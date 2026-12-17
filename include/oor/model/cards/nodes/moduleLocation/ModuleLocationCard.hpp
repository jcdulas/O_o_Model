#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One ModuleLocation card: the position of a module in the main model, given by three points of the module and the
// three points of module 0 that they must be moved onto. The module is rotated and translated until each pointA<i> lies
// where pointB<i> is.
//
// Record: ModuleLocation;id;pointA1;pointA2;pointA3;pointB1;pointB2;pointB3
// id is the number of a primary, repeated or mirrored module, a plain integer (a [model;ModuleSection] section is not a
// card of the model). pointA1 to pointA3 are Node or GeomPoint IDs of three non-collinear points in the Bulk Data of
// the module (the section of id, or the one that the ModuleBulkOptions of a copied module names as sourceModuleId):
// they are points of another section, so the card keeps them as plain IDs and no reference is looked up for them.
// pointB1 to pointB3 are Node or GeomPoint IDs of module 0, with the same relative positions as the pointA<i>:
// references to the points of the main Bulk Data. Three points are required even when the module touches the model at
// one or two points.
//
// The card can see that each triple is made of three different IDs; the collinearity and the equal shape of the two
// triples need the coordinates, so they are checks of the model. The format puts the card in the main Bulk
// Data only, a rule of the deck.
//
// One ModuleLocation per module: the id is unique per card type (IdSpace::PerCardType, category Other).
struct ModuleLocationCard
{
    base::EntityId id = 0;      // the module that is placed
    base::EntityId pointA1 = 0; // the three points in the module (plain IDs)
    base::EntityId pointA2 = 0;
    base::EntityId pointA3 = 0;
    base::EntityId pointB1 = 0; // the three points of module 0 that they are moved onto
    base::EntityId pointB2 = 0;
    base::EntityId pointB3 = 0;
};

} // namespace oor::model
