#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The axis of a coordinate system that a ModuleRotationByFrame turns about. The three words that start with Minus are
// the negative side of the axis. The enumerators are numbered in the order of MODULE_ROTATION_BY_FRAME_AXIS_WORDS.
enum class ModuleRotationByFrameAxis : std::uint8_t
{
    X,
    Y,
    Z,
    MinusX, // MinusXAxis
    MinusY, // MinusYAxis
    MinusZ  // MinusZAxis
};

inline constexpr std::array<std::string_view, 6> MODULE_ROTATION_BY_FRAME_AXIS_WORDS{
    "XAxis", "YAxis", "ZAxis", "MinusXAxis", "MinusYAxis", "MinusZAxis"};

// One ModuleRotationByFrame card: a rotation of a module about an axis of a coordinate system, optionally turning about
// a reference point. The move takes effect only when a ModuleMoveSequence names its id.
//
// Record: ModuleRotationByFrame;id;frameId;referenceNode;axis;magnitude
// frameId is a coordinate system of the main Bulk Data, blank or 0 for the basic system; the module turns about its
// origin when referenceNode is blank. referenceNode is the Node or GeomPoint the module turns about (module 0), blank
// or 0 for the origin of frameId. axis is the axis of frameId, one of XAxis, YAxis, ZAxis, MinusXAxis, MinusYAxis and
// MinusZAxis, and has no default, so it is required. magnitude is the angle in degrees, any real but zero, also
// required. (The format names the fourth field RIDS in its layout and referenceNode in its description: it is the
// reference point.)
//
// The id is one number of the move kinds (see ModuleTranslationCard): IdSpace::PerCardType in the category
// ModuleMove.
struct ModuleRotationByFrameCard
{
    base::EntityId id = 0;            // the move, referenced by a ModuleMoveSequence
    base::EntityId frameId = 0;       // the coordinate system, 0 for the basic system
    base::EntityId referenceNode = 0; // the reference point, 0 for the origin of frameId
    ModuleRotationByFrameAxis axis = ModuleRotationByFrameAxis::X;
    double magnitude = 0.0; // the angle in degrees, never zero
};

} // namespace oor::model
