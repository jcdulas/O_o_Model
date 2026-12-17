#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <string>
#include <string_view>

namespace oor::model
{

// One Beam2Defaults card: the default propId, orientation and offsetKind of the Beam2 cards that leave them blank.
//
// Record: Beam2Defaults;propId;orientation1;orientationNode;orientation2;orientation3;offsetKind
//
// The defaults are applied when a deck is read, to the blank propId, orientation and offsetKind of every Beam2,
// wherever the Beam2Defaults is in the deck (Beam2Table::finishRead): a blank propId is `propId` (id when the
// Beam2Defaults gives none), a blank orientation is the grid point or the vector of the Beam2Defaults, a blank
// offsetKind is `offsetKind`. A Beam2Defaults added to a model afterwards gives them with Model::applyDefaults
// (Model.apply_defaults in Python), to the Beam2s that still note blank fields (those read before it existed, and the
// Beam2s added from Python without a propId). The format gives no default for the pin flags, so there is none. Only one
// Beam2Defaults may appear.
struct Beam2DefaultsCard
{
    static constexpr std::string_view DEFAULT_OFFSET_KIND = "OffsetsGlobalGlobalGlobal";

    base::EntityId propId = 0;              // 0: no default propId (a blank propId stays id)
    std::array<double, 3> orientation = {}; // orientation1 orientation2 orientation3: the default orientation vector
                                            // (unused when orientationNode is given)
    base::EntityId orientationNode = 0; // the default grid point for the orientation vector; 0: the vector form
    std::string offsetKind{DEFAULT_OFFSET_KIND};

    [[nodiscard]] bool usesGridPoint() const noexcept { return orientationNode != 0; }
    // False for a Beam2Defaults that gives no orientation (all blank): the Beam2s keep the zero vector.
    [[nodiscard]] bool givesOrientation() const noexcept
    {
        return orientationNode != 0 || orientation[0] != 0.0 || orientation[1] != 0.0 || orientation[2] != 0.0;
    }
};

} // namespace oor::model
