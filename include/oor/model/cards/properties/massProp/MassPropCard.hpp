#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One scalar mass property of a MassProp card.
//
// Record: MassProp;id1;mass1;id2;mass2;id3;mass3;id4;mass4
//
// A card with several properties gives one MassPropCard value each, written as a card of its own. A blank mass is 0.0
// (the format gives no default).
struct MassPropCard
{
    base::EntityId id = 0;
    double mass = 0.0; // the mass
};

} // namespace oor::model
