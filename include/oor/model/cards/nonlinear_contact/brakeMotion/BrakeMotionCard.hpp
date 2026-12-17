#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// form of a BrakeMotion: the kind of motion of a body of a brake system. The enumerators are numbered in the order of
// MOTION_FORM_WORDS.
enum class BrakeMotionForm : std::uint8_t
{
    Rotat, // RotationMotion: a rotation about an axis through a center
    Trans  // TranslationMotion: a translation along a direction
};

inline constexpr std::array<std::string_view, 2> MOTION_FORM_WORDS{"RotationMotion", "TranslationMotion"};

// One BrakeMotion card (SOL 400): the motion direction of a body of a brake system, which a BrakeSystem names
// (firstMotionId, secondMotionId).
//
// Record: BrakeMotion;id;velocity;form;cosineX;cosineY;cosineZ;xCoord;yCoord;zCoord
// ID is the number of the motion. velocity is the angular velocity of a rotation or the velocity of a translation; the
// format says it is not used now (it is designed for velocity-related brake analysis), so it is a real that defaults to
// 0.0. form is RotationMotion or TranslationMotion (required: the two forms cannot be given together on one card).
// cosineX, cosineY and cosineZ are the direction cosines in the basic system of the axis of rotation (RotationMotion)
// or of the direction of the translation (TranslationMotion); xCoord, yCoord and zCoord are the coordinates in the
// basic system of the center of rotation, so they belong to RotationMotion only (a translation has no center: they are
// refused for a TranslationMotion unless they are zero). A blank real is 0.0 in the format, so a blank cosine or
// coordinate is stored as 0.0; the direction must not be the zero vector.
struct BrakeMotionCard
{
    base::EntityId id = 0;
    double velocity = 0.0;
    BrakeMotionForm form = BrakeMotionForm::Rotat;
    double cosineX = 0.0; // direction cosines
    double cosineY = 0.0;
    double cosineZ = 0.0;
    double xCoord = 0.0; // center of rotation (RotationMotion only)
    double yCoord = 0.0;
    double zCoord = 0.0;

    [[nodiscard]] bool operator==(const BrakeMotionCard&) const noexcept = default;
};

} // namespace oor::model
