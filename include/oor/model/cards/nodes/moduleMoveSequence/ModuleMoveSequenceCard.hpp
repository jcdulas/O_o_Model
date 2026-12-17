#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One ModuleMoveSequence card: the sequence of moves that repositions a module, given as the numbers of
// ModuleTranslation, ModuleRotationByPoints, ModuleRotationByFrame, ModuleMirrorByPoints and ModuleMirrorByFrame cards,
// applied in the order of the list.
//
// Record: ModuleMoveSequence;id;<moveIds: moveId>
// The list goes on over the continuation lines, with no end marker, and has at least one move (moveId1). A blank field
// between two moves is skipped. id is the number of a primary or copied module, a plain integer (a
// [model;ModuleSection] section is not a card of the model); the format asks for a ModuleBulkOptions entry of the same
// id with kind=Move, a rule between cards. The format says that a ModuleMirrorByPoints or ModuleMirrorByFrame may only
// be named in moveId1: the card does not know which kind each moveId names, so that is a check of the model, not of the
// card. The format puts the card in the main Bulk Data only.
//
// One ModuleMoveSequence per module: the id is unique per card type (IdSpace::PerCardType, category Other).
struct ModuleMoveSequenceCard
{
    base::EntityId id = 0;               // the module that the moves reposition
    std::vector<base::EntityId> moveIds; // moveId1, moveId2, ...: the moves, in order
};

} // namespace oor::model
