#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One NodeDefaults card: the default positionFrameId, displacementFrameId, permanentConstraints and superelementId of
// every Node whose field is blank.
//
// Record: NodeDefaults;positionFrameId;displacementFrameId;permanentConstraints;superelementId
//
// The defaults are applied when a deck is read, to the blank fields of the Node cards, wherever the NodeDefaults is in
// the deck (NodeTable::finishRead), and again by Model::applyDefaults (Model.apply_defaults in Python), which is how a
// NodeDefaults added to a model afterwards gives its defaults to the Node cards that still note blank fields. A Node
// added from Python without a positionFrameId, displacementFrameId, permanentConstraints or superelementId notes it as
// blank. Only one NodeDefaults may appear.
struct NodeDefaultsCard
{
    base::EntityId positionFrameId = 0;     // coordinate system of the grid locations (0 = basic)
    base::EntityId displacementFrameId = 0; // coordinate system of the displacements (-1 is allowed, 0 = basic)
    std::int32_t permanentConstraints = 0;  // permanent single-point constraints, as digits 1..6 (0 = none)
    base::EntityId superelementId = 0;
};

} // namespace oor::model
