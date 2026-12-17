#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AeroNodeScale card: the reference lengths that scale the coordinates of the aerodynamic grid points (AeroNode)
// which name it.
//
// Record: AeroNodeScale;id;referenceLength1;referenceLength2;referenceLength3
// A grid point that gives this id has each coordinate xCoord<i> multiplied by XiREF (XiS = xCoord<i> * XiREF). The
// coordinates are the ones given in the system positionFrameId of the AeroNode, and the scaling comes before the
// transformation of the point to the basic system. A blank reference length is 1.0, which leaves the coordinate as it
// is.
//
// The format puts no limit on a reference length (it only says "real"): a factor of 0.0 flattens the mesh in
// that direction and a negative one mirrors it, so the card checks only that the numbers are finite. The AeroNode,
// AeroTria3, AeroQuad4 and AeroNodeScale cards are a portable description of an aerodynamic mesh: no aerodynamics are
// built on it.
struct AeroNodeScaleCard
{
    static constexpr double DEFAULT_REFERENCE_LENGTH = 1.0;

    base::EntityId id = 0; // the number an AeroNode gives in its id field; unique among the AeroNodeScale cards
    double referenceLength1 = DEFAULT_REFERENCE_LENGTH;
    double referenceLength2 = DEFAULT_REFERENCE_LENGTH;
    double referenceLength3 = DEFAULT_REFERENCE_LENGTH;
};

} // namespace oor::model
