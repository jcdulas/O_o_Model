#pragma once

#include "oor/model/cards/optimisation/designRespStructural/DesignRespStructuralCard.hpp"
#include "oor/model/references/ReferenceVisitor.hpp"

namespace oor::model
{

// Visits the numbers of a DesignRespStructural that name cards, and stores what the visitor returns. What a number
// names depends on the response type: the attributes<i> of Displacement, ConstraintForce, the frequency, time and
// random responses are grid points; those of Stress, Strain, ElemForce, the composite and the frequency element
// responses are elements when ownerKind is Elements and properties of the type ownerKind names otherwise; NodeForce
// names elements; FractionalMass and WeightPerPropertyId name properties by ownerKind; the attribute1 of AeroFlutter is
// a set of modes and that of RadiatedPower a TypedIdList; attributeA of NodeForcePanel is a grid point and that of
// WeightPerPropertyId a material; the ownerKind of a PSD response and the attributeB of a RootMeanSquare response
// number a RandomSpectralDensity. A number next to the word Through is the end of a range, which may name nothing. The
// responses of types that the library does not type (the aeroelastic ones) and the card types it does not type name
// nothing that could be looked up.
void visitDesignRespStructuralReferences(DesignRespStructuralCard& card, ReferenceVisitor& visitor);

} // namespace oor::model
