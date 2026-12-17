#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One AeroBody card: an aerodynamic body (a slender body surrounded by an interference tube) for the Doublet-Lattice
// method, given by its leading point and its length.
//
// Record: AeroBody;id;propId;positionFrameId;slenderElemCount;interferenceElemCount;slenderListId;interferenceListId;
//     interferenceGroupId;xCoord1;yCoord1;zCoord1;length
// Point 1 (xCoord1, yCoord1, zCoord1) is the nose of the body, in the coordinate system positionFrameId (0 is the basic
// system); the body runs length behind it along the x axis of the aerodynamic coordinate system of the
// AeroUnsteadyParams or AeroStaticParams card. propId names an AeroBodyProp, which gives the half-widths.
// interferenceGroupId is the interference group: elements of different groups do not interact. The format allows zero
// for interferenceGroupId (AeroLiftingPanel wants a positive one) and gives it no default, so the field is required but
// may be 0.
//
// The body is cut in two ways, each with its own pair of fields. The slender body elements are slenderElemCount equal
// divisions when slenderElemCount is positive, else the division points of the AeroFactorList slenderListId; the
// interference elements are interferenceElemCount equal divisions, else the points of the AeroFactorList
// interferenceListId (a list has one point more than the elements it cuts). A body needs both: slenderElemCount or
// slenderListId, and interferenceElemCount or interferenceListId (the format asks for one interference element at
// least). Like the AeroLiftingPanel lists, slenderListId and interferenceListId are used only when their number is
// zero, and the card keeps both when a deck gives both.
//
// The beams and connection points are numbered sequentially from id on, so the card owns slenderElemCount +
// interferenceElemCount IDs when both are numbers, and one less than the points of each list otherwise (the
// ReferenceTarget::AeroBox of a spline). The rules that need other cards are not checked here: a body needs at least
// two slender body elements (which a list gives through its AeroFactorList), and the AeroFactorList of the half-widths
// in the AeroBodyProp has one value more than the elements it describes.
//
// length is the length of the body and is positive. A blank xCoord1, yCoord1 or zCoord1 is 0.0, as for
// AeroLiftingPanel.
struct AeroBodyCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    base::EntityId positionFrameId = 0;
    std::int32_t slenderElemCount = 0;
    std::int32_t interferenceElemCount = 0;
    base::EntityId slenderListId = 0;
    base::EntityId interferenceListId = 0;
    base::EntityId interferenceGroupId = 0;
    std::array<double, 3> point1 = {}; // xCoord1, yCoord1, zCoord1: the nose of the body, in positionFrameId
    double length = 0.0;
};

} // namespace oor::model
