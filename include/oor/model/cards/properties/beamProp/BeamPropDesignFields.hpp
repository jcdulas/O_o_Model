#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a BeamProp that a DesignPropRelationLinear or DesignPropRelationEquation drives. A field of a station
// is named with the station: A, A(A) (the same: end A), A(B) (the station at X/XB = 1.0) and A(1), A(2), ... (the
// stations after end A in the order the card gives them, the one at X/XB = 1.0 included: the solver lists a BeamProp of
// two stations as bendingInertia1(A), bendingInertia1(1) and bendingInertia1(B), with bendingInertia1(1) the value of
// end B); the fields of a station are A, bendingInertia1, bendingInertia2, productInertia12, torsionConstant,
// nonStructMass and stressPointCy to stressPointFz. The fields of the whole beam are shearFactor1, shearFactor2,
// shearRelief1, shearRelief2, nsmInertia(A), nsmInertia(B), warpingCoefficient(A), warpingCoefficient(B),
// nsmCenterY(A), nsmCenterZ(A), nsmCenterY(B), nsmCenterZ(B), neutralAxisY(A), neutralAxisZ(A), neutralAxisY(B) and
// neutralAxisZ(B). By positive FID only the fields of end A: A 4, bendingInertia1 5, bendingInertia2 6,
// productInertia12 7, torsionConstant 8, nonStructMass 9 and stressPointCy to stressPointFz 12 to 19 (the positions
// after end A depend on the stress lines the card has: name them). By negative FID the word of the element property
// table: five words, then sixteen for each station (in order of X/XB), whose area is the third, so the area of end A is
// FID -8 (the public SOL 200 decks drive the BeamProp with it).
[[nodiscard]] const DesignableCard& beamPropDesignFields();

} // namespace oor::model
