#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace oor::model
{

// One Beam2 card: a beam element.
//
// Record: Beam2;id;propId;nodeA;nodeB;orientation1;orientationNode;orientation2;orientation3;offsetKind;pinFlagsA;
//     pinFlagsB;offset1A;offset2A;offset3A;offset1B;offset2B;offset3B;warpingPointA;warpingPointB
//
// Field 5 is an integer (orientationNode) or a real (orientation1): `orientationNode` and `orientation` are the two
// forms, `orientationNode == 0` meaning the vector form. In the vector form a blank orientation1, orientation2 or
// orientation3 is 0.0. A Beam2Defaults card gives the defaults of propId, the orientation and offsetKind for the blank
// fields: they are applied when a deck is read (Beam2Table::finishRead), wherever the Beam2Defaults is in the deck.
// Without a Beam2Defaults, a blank propId is id and a blank orientation is the zero vector. Field 8 holds the
// offsetKind word only: a real there (an obsolete flag of the format) is an error.
struct Beam2Card
{
    static constexpr std::string_view DEFAULT_OFFSET_KIND = "OffsetsGlobalGlobalGlobal";
    // The bits of `blankFields`: the fields that were blank in the deck, which a Beam2Defaults card may give a default.
    static constexpr std::uint8_t BLANK_PROP_ID = 1;
    static constexpr std::uint8_t BLANK_ORIENTATION1 = 2; // field 5, orientation1 or orientationNode
    static constexpr std::uint8_t BLANK_ORIENTATION2 = 4;
    static constexpr std::uint8_t BLANK_ORIENTATION3 = 8;
    static constexpr std::uint8_t BLANK_OFFSET_KIND = 16;

    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;

    std::array<double, 3> orientation = {}; // orientation1 orientation2 orientation3: the orientation vector (unused
                                            // when orientationNode is given; then all zero)
    base::EntityId orientationNode = 0;          // the grid point that gives the orientation vector; 0: the vector form
    std::string offsetKind{DEFAULT_OFFSET_KIND}; // how offsets and the orientation vector are interpreted:
                                                 // a word of BAR_OFFSET_KIND_WORDS (or an old code: "1", "2")

    std::int32_t pinFlagsA = 0; // pin flags at ends A and B: digits 1..6 in ascending order, 0 for none
    std::int32_t pinFlagsB = 0;
    std::array<double, 3> offsetA = {}; // offset1A offset2A offset3A: offset vector at end A
    std::array<double, 3> offsetB = {}; // offset1B offset2B offset3B: offset vector at end B

    base::EntityId warpingPointA =
        0; // scalar or grid points that carry the warping variables at ends A and B; 0 for none
    base::EntityId warpingPointB = 0;

    // The BLANK_* bits of the fields that are blank (left out of the card, not zero), until the Beam2Defaults defaults
    // are applied: they stay while no Beam2Defaults exists, so that one added later gives them their defaults
    // (Model::applyDefaults). It is not written; setting a field clears its bit (the Python setters do).
    std::uint8_t blankFields = 0;

    [[nodiscard]] bool usesGridPoint() const noexcept { return orientationNode != 0; }
};

} // namespace oor::model
