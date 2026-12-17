#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/BoundaryBox.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"

#include <optional>

namespace oor::model
{

// One EulerBarrier card (SOL 700): faces of an Euler mesh that material cannot cross. It overrules the
// EulerFlowBoundary and EulerTimeFlowBoundary definitions of the same faces. No other entry of the format has
// this name.
//
// Record: EulerBarrier;id;contactBodyId;meshId;meshFace;skinFriction;minX;maxX;minY;maxY;minZ;maxZ
// id numbers the barrier. The faces are chosen in one of three ways, which exclude each other in this order:
// contactBodyId, the number of a set of ContactSegment cards that lists the element faces (it also gives the barrier
// inside the mesh); else meshFace, one of the six faces of the mesh box; else the box minX to maxZ on the boundary of
// the mesh. A choice that is outranked is kept as given and ignored by the solver. mesh is the Euler mesh the barrier
// belongs to; it is used only when several meshes exist and contactBodyId is blank, and a blank mesh means all of them.
// skinFriction is the skin friction coefficient (not negative): the solver uses it only with a viscous fluid, and a
// blank skinFriction means no slip at the wall, which is not the same thing as 0.0 (free slip), so a blank is kept as
// such. The box has the defaults and the shape of BoundaryBox.
struct EulerBarrierCard
{
    base::EntityId id = 0;            // unique among the barriers
    base::EntityId contactBodyId = 0; // a set of ContactSegment cards, 0 when blank
    base::EntityId meshId = 0;        // an Euler mesh, 0 when blank
    std::optional<BoundaryFace> meshFace;
    std::optional<double> skinFriction;
    BoundaryBox box;
};

} // namespace oor::model
