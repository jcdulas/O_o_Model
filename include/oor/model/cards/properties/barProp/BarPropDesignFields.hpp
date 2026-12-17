#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a BarProp that a DesignPropRelationLinear or DesignPropRelationEquation drives: A, bendingInertia1,
// bendingInertia2, torsionConstant, NonStructMass, stressPointCy to stressPointFz, shearFactor1, shearFactor2 and
// productInertia12. By positive FID the position on the card (A 4, bendingInertia1 5, bendingInertia2 6,
// torsionConstant 7, NonStructMass 8, stressPointCy 12 to stressPointFz 19, shearFactor1 22, shearFactor2 23,
// productInertia12 24); by negative FID the word of the element property table (A -3, the common decks, bendingInertia1
// -4, bendingInertia2 -5, torsionConstant -6, nonStructMass -7, stressPointCy -9 to stressPointFz -16, shearFactor1
// -17, shearFactor2 -18, productInertia12 -19).
[[nodiscard]] const DesignableCard& barPropDesignFields();

} // namespace oor::model
