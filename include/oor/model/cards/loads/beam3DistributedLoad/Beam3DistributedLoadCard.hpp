#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The coordinate system the load vector N is measured in (the frameId field): the words BasicFrame, LocalFrame and
// Element, or the ID of a coordinate system. The first three enumerators are numbered in the order of
// BEAM3_LOAD_FRAME_WORDS.
enum class Beam3DistributedLoadFrame : std::uint8_t
{
    Basic,     // BasicFrame, 0 or blank (the default)
    Local,     // LocalFrame: the local coordinate system
    Element,   // Element: the element coordinate system
    Coordinate // the ID of a coordinate system, in Beam3DistributedLoadCard::cid
};

inline constexpr std::array<std::string_view, 3> BEAM3_LOAD_FRAME_WORDS{"BasicFrame", "LocalFrame", "Element"};

// What the load is: a force, a moment or a bimoment per unit length (the kind field, required). The enumerators follow
// BEAM3_LOAD_TYPE_WORDS.
enum class Beam3DistributedLoadType : std::uint8_t
{
    Force,
    Moment,
    Bimoment
};

inline constexpr std::array<std::string_view, 3> BEAM3_LOAD_TYPE_WORDS{"Force", "Moment", "WarpingBimoment"};

// One Beam3DistributedLoad card: a distributed load on a Beam3 element, over the whole length of the beam axis, along
// the line of the shear center.
//
// Record: Beam3DistributedLoad;id;elemId;frameId;directionX;directionY;directionZ;kind;scaleFactor;pressureA;
//     pressureB;pressureC
// The load at the node j of the element (j = A, B, C) is scaleFactor x P(j) x N: N gives the direction, and its length
// counts in the magnitude (it is not normalised). At least one of directionX, directionY and directionZ is not zero;
// the format gives no default for them, so a blank one is 0.0. frameId is BasicFrame when blank; the words and the
// integer are the `frame` and, for a coordinate system, `cid` (0 for the three words). scaleFactor is 1.0 and each P(j)
// is 0.0 when blank; kind is required. elemId is a Beam3, an element of the structural model (the card visits it as any
// element: that it is a Beam3 is a rule between cards).
struct Beam3DistributedLoadCard
{
    base::EntityId id = 0;
    base::EntityId elemId = 0;
    Beam3DistributedLoadFrame frame = Beam3DistributedLoadFrame::Basic;
    base::EntityId frameId = 0;             // the coordinate system when frame is Coordinate, else 0
    std::array<double, 3> n{0.0, 0.0, 0.0}; // directionX, directionY, directionZ
    Beam3DistributedLoadType kind = Beam3DistributedLoadType::Force;
    double scaleFactor = 1.0;
    std::array<double, 3> p{0.0, 0.0, 0.0}; // P(A), P(B), P(C)

    [[nodiscard]] bool operator==(const Beam3DistributedLoadCard&) const noexcept = default;
};

} // namespace oor::model
