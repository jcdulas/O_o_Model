#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

namespace oor::model
{

// The frame of reference of a RotorModel3D (frame): fixed (FixedEnd, the default) or rotating with the rotor
// (Rotation).
enum class RotorModel3DFrame : std::uint8_t
{
    Fixed,   // FixedEnd
    Rotating // Rotation
};

// The words of frame, in the order of RotorModel3DFrame.
inline constexpr std::array<std::string_view, 2> ROTOR_FRAME_WORDS{"FixedEnd", "Rotation"};

// One RotorModel3D card: the 3D model of a rotor, as the elements or the properties that make it and the grid points of
// its axis of rotation.
//
// Record: RotorModel3D;id;frame;<keyed sections>
//   Elements;<elements: elemId>
//   Property;<properties: propId>
//   Axis;<axisNodes: axisNode>
// frame is FixedEnd unless it says Rotation; a blank is FixedEnd, a default that does not depend on another field, so
// it is stored as FixedEnd and written as a blank. A rotor lists elements, properties or both, and then Elements comes
// first (the format makes the order of the listKind groups matter), so a Property before an Elements is refused. The
// IDs of Elements and Property are single IDs and ascending "a Through b" ranges (the format has no By here); a range
// is kept as the `ContactRun` of the contact cards. The Axis lists at least two grid points that need not belong to the
// rotor. That RotorAxisym, RotorLineNodes and RotorSuperelement go only with the frame FixedEnd is a rule between cards
// that the card does not check.
struct RotorModel3DCard
{
    base::EntityId id = 0;
    RotorModel3DFrame frame = RotorModel3DFrame::Fixed;
    std::vector<ContactRun> elements;   // Elements; empty when the card has no such line
    std::vector<ContactRun> properties; // Property
    std::vector<base::EntityId> axis;   // Axis: the grid points of the axis of rotation

    [[nodiscard]] bool operator==(const RotorModel3DCard&) const noexcept = default;
};

} // namespace oor::model
