#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One ModuleTranslation card: a translation of a module, given as a vector between two points of the main Bulk Data.
// The move takes effect only when a ModuleMoveSequence names its id (a ModuleTranslation nobody names moves nothing).
//
// Record: ModuleTranslation;id;startNode;endNode;magnitude
// startNode and endNode are the Node or GeomPoint IDs of the start and the end of the vector, both in module 0.
// magnitude is the length of the translation: a blank or a zero means the length of the vector itself, so the field is
// a real with the default 0.0 and the card keeps the zero (a magnitude of zero is the default, not "no move"). The
// format puts the card in the main Bulk Data only (a fatal error after [model;ModuleSection]): a rule of the deck,
// which the reader leaves to the checks. The card refuses a startNode and an endNode that are the same point: the
// format does not say it, but a vector between a point and itself has no direction.
//
// The id is a number of the move kinds (ModuleTranslation, ModuleRotationByPoints, ModuleRotationByFrame,
// ModuleMirrorByPoints, ModuleMirrorByFrame), which a ModuleMoveSequence names: one number space for the five kinds,
// IdSpace::PerCardType in the category ModuleMove.
struct ModuleTranslationCard
{
    base::EntityId id = 0;        // the move, referenced by a ModuleMoveSequence
    base::EntityId startNode = 0; // the point where the translation vector starts
    base::EntityId endNode = 0;   // the point where it ends
    double magnitude = 0.0;       // the magnitude; 0.0 means the length of the vector
};

} // namespace oor::model
