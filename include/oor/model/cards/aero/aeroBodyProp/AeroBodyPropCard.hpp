#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The orientation of an AeroBodyProp: the motion the bodies may have in the aerodynamic coordinate system (the
// aeroFrameId of the AeroUnsteadyParams card). ZDirection allows motion in the z direction, YDirection in the y
// direction, PlaneZy in both.
enum class BodyOrientation : std::uint8_t
{
    Z,
    Y,
    ZY
};

// The words of the format, in the order of the enumerators.
inline constexpr std::array<std::string_view, 3> AERO_BODY_PROP_ORIENTATION_WORDS{"ZDirection", "YDirection",
                                                                                  "PlaneZy"};

// One AeroBodyProp card: the cross section of the AeroBody bodies that name it, and the angles at which the
// interference elements receive.
//
// Record: AeroBodyProp;id;orientation;width;aspectRatio;slenderHalfWidthListId;interferenceHalfWidthListId;
//     angleListId1;angleListId2;angleList1FirstElem;angleList1LastElem;angleList2FirstElem;angleList2LastElem
// A body is a slender body in an interference tube. width is the reference half-width of the body and the half-width of
// a tube of constant width, aspectRatio the aspect ratio of the tube (height over width); both are required and
// positive. slenderHalfWidthListId and interferenceHalfWidthListId name AeroFactorList cards with the half-widths at
// the ends of the slender body elements and of the interference elements (one value more than the elements: a rule
// between cards); a blank or zero field means that width holds everywhere, and the card keeps both as 0. angleListId1
// and angleListId2 name the AeroFactorList cards of the two arrays of angles (in degrees) at which the interference
// elements receive; each pair angleList1FirstElem<i>, angleList1LastElem<i> gives the first and the last interference
// element of a body that use the first array, the other elements use the second (the elements of each body are counted
// from one). Blank is 0 for all of them. The format draws two pairs: this card refuses fields after angleList2LastElem,
// since only two arrays of angles exist. A range ends at or after its first element.
//
// The second line is written only when a range is given: the format does not ask for it.
struct AeroBodyPropCard
{
    base::EntityId id = 0;
    BodyOrientation orientation = BodyOrientation::Z;
    double width = 0.0;
    double aspectRatio = 0.0;
    // AeroFactorList: half-widths of the slender body elements, 0 when blank
    base::EntityId slenderHalfWidthListId = 0;
    // AeroFactorList: half-widths of the interference elements, 0 when blank
    base::EntityId interferenceHalfWidthListId = 0;
    base::EntityId angleListId1 = 0;                // an AeroFactorList of angles, 0 when blank
    base::EntityId angleListId2 = 0;
    base::EntityId angleList1FirstElem = 0; // the first interference element of a range, 0 when blank
    base::EntityId angleList1LastElem = 0;  // the last one
    base::EntityId angleList2FirstElem = 0;
    base::EntityId angleList2LastElem = 0;
};

} // namespace oor::model
