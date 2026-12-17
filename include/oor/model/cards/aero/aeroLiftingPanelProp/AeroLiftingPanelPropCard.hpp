#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One AeroLiftingPanelProp card: the property of the AeroLiftingPanel panels that name it, which lists the
// aerodynamic bodies (AeroBody cards) that interact with them in the Doublet-Lattice method.
//
// Record: AeroLiftingPanelProp;id;body1;body2;body3;body4;body5;body6
// Each bodies<i> is the id of an AeroBody. The bodies must be in the interference group of the panels (the
// interferenceGroupId of the AeroBody), and each must be an AeroBody of the model; both are rules between cards, not
// checked here. The card is required even for a panel with no bodies: all the bodies<i> are then blank, which the card
// keeps as zeros. A blank may not sit between two bodies: the format forbids embedded blanks, so the bodies are the
// first fields.
struct AeroLiftingPanelPropCard
{
    static constexpr std::size_t BODY_COUNT = 6;

    base::EntityId id = 0;
    std::array<base::EntityId, BODY_COUNT> bodies = {}; // body1 to body6: the AeroBody bodies, 0 where blank
};

} // namespace oor::model
