#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <string>
#include <string_view>

namespace oor::model
{

// One Bar2Defaults card: the default propId, orientation and offsetKind of the Bar2 cards that leave them blank.
//
// Record: Bar2Defaults;propId;orientation1;orientationNode;orientation2;orientation3;offsetKind
//
// The defaults are applied when a deck is read, to the blank propId, orientation and offsetKind of every Bar2, wherever
// the Bar2Defaults is in the deck (Bar2Table::finishRead): a blank propId is `propId` (id when the Bar2Defaults gives
// none), a blank orientation is the grid point or the vector of the Bar2Defaults, a blank offsetKind is `offsetKind`. A
// Bar2Defaults added to a model afterwards gives them with Model::applyDefaults (Model.apply_defaults in Python), to
// the Bar2s that still note blank fields (those read before it existed, and the Bar2s added from Python without a
// propId). The format
//  gives no default for the pin flags, so there is none. Only one Bar2Defaults may appear.
struct Bar2DefaultsCard
{
    static constexpr std::string_view DEFAULT_OFFSET_KIND = "OffsetsGlobalGlobalGlobal";

    base::EntityId propId = 0;              // 0: no default propId (a blank propId stays id)
    std::array<double, 3> orientation = {}; // orientation1 orientation2 orientation3: the default orientation vector
                                            // (unused when orientationNode is given)
    base::EntityId orientationNode = 0; // the default grid point for the orientation vector; 0: the vector form
    std::string offsetKind{DEFAULT_OFFSET_KIND};

    [[nodiscard]] bool usesGridPoint() const noexcept { return orientationNode != 0; }
    // False for a Bar2Defaults that gives no orientation (all blank): the Bar2s keep the zero vector.
    [[nodiscard]] bool givesOrientation() const noexcept
    {
        return orientationNode != 0 || orientation[0] != 0.0 || orientation[1] != 0.0 || orientation[2] != 0.0;
    }
};

} // namespace oor::model
