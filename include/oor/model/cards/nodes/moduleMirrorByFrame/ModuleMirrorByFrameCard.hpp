#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The pair of axes of a coordinate system that span the mirror plane of a ModuleMirrorByFrame. The enumerators are
// numbered in the order of MODULE_MIRROR_BY_FRAME_AXES_WORDS. The format lists the pair in both orders (PlaneXy
// and PlaneYx,
// ...) and gives no difference between them, so each is kept as written.
enum class ModuleMirrorByFrameAxes : std::uint8_t
{
    Xy,
    Xz,
    Yz,
    Yx,
    Zx,
    Zy
};

inline constexpr std::array<std::string_view, 6> MODULE_MIRROR_BY_FRAME_AXES_WORDS{"PlaneXy", "PlaneXz", "PlaneYz",
                                                                                   "PlaneYx", "PlaneZx", "PlaneZy"};

// One ModuleMirrorByFrame card: a mirror image of a module in a plane given by two axes of a coordinate system. The
// move takes effect only when a ModuleMoveSequence names its id, in its first id field (a rule between cards).
//
// Record: ModuleMirrorByFrame;id;frameId;referenceNode;axes
// frameId is a coordinate system of the main Bulk Data, blank or 0 for the basic system; the plane passes through its
// origin when referenceNode is blank. referenceNode is the Node or GeomPoint of module 0 the plane passes through,
// blank or 0 for the origin of frameId. (The format description says an ID or coordinates of the point, and types the
// field as an integer: the card reads an integer.) axes has no default, so it is required.
//
// The id is one number of the move kinds (see ModuleTranslationCard): IdSpace::PerCardType in the category
// ModuleMove.
struct ModuleMirrorByFrameCard
{
    base::EntityId id = 0;            // the move, referenced by a ModuleMoveSequence
    base::EntityId frameId = 0;       // the coordinate system, 0 for the basic system
    base::EntityId referenceNode = 0; // the point the plane passes through, 0 for the origin of frameId
    ModuleMirrorByFrameAxes axes = ModuleMirrorByFrameAxes::Xy;
};

} // namespace oor::model
