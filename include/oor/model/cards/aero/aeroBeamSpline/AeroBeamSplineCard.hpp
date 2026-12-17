#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/aero/AeroSupport.hpp"

namespace oor::model
{

// One AeroBeamSpline card: a beam spline, a line along which the structure bends and twists, that carries the
// displacements of a set of structural grid points to a row of aerodynamic boxes (or the elements of a body) and the
// forces back.
//
// Record: AeroBeamSpline;id;aeroPanelId;firstBox;lastBox;nodeSetId;linearFlexibility;bendingTorsionRatio;frameId;
//     rotationFlexibilityX;rotationFlexibilityY;usage
// Field 11 (the blank cell before usage) is not used. aeroPanelId is the aerodynamic element (an AeroLiftingPanel,
// AeroBody, AeroMachBoxPanel, AeroStripPanel, AeroPistonPanel, ReferenceTarget::AeroElement) that is interpolated: a
// panel, or a slender body (AeroBody). firstBox to lastBox are the first and last box of the panel, or body element,
// that the spline moves (ReferenceTarget::AeroBox: a number that no aerodynamic panel or body owns is not an error
// here, because with the Mach box method the numbers count the (x, y) pairs of an AeroFactorList). lastBox is not below
// firstBox (the format field table says lastBox >= firstBox; its text loses the sign). nodeSetId is the IdList or
// TypedIdList of structural grid points. frameId is the rectangular coordinate system whose y axis, projected on the
// plane of the panel, is the axis of the beam; a body takes its axis from the aerodynamic x axis and ignores it. The
// basic system (0) is the default.
//
// The three flexibilities smooth the fit: linearFlexibility (zero or more, 0.0 by default) for the linear attachment,
// rotationFlexibilityX and rotationFlexibilityY for the rotations about the x and y axes of the spline. A zero value
// attaches rigidly and a NEGATIVE rotationFlexibilityX or rotationFlexibilityY removes the attachment of that rotation
// altogether, so their sign is meaningful and is kept. They have no default and are often left blank: a blank is 0.0, a
// rigid attachment. bendingTorsionRatio is the ratio of the torsional to the bending flexibility (EI/GJ, positive, 1.0
// by default; 1.0 for a body).
//
// The continuation line is required, so the card always writes rotationFlexibilityX and rotationFlexibilityY, zeros
// included, and reads a card without it as two zeros.
struct AeroBeamSplineCard
{
    base::EntityId id = 0;
    base::EntityId aeroPanelId = 0;
    base::EntityId firstBox = 0;
    base::EntityId lastBox = 0;
    base::EntityId nodeSetId = 0;
    double linearFlexibility = 0.0;
    double bendingTorsionRatio = 1.0;
    base::EntityId frameId = 0;
    double rotationFlexibilityX = 0.0;
    double rotationFlexibilityY = 0.0;
    SplineUsage usage = SplineUsage::Both;
};

} // namespace oor::model
