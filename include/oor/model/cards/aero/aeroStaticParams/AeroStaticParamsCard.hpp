#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// The AeroStaticParams card: the basic parameters of a static aeroelastic analysis (trim, divergence, stability
// derivatives). A model has one; the table reports a second one when a deck is read.
//
// Record: AeroStaticParams;aeroFrameId;referenceFrameId;referenceChord;referenceSpan;referenceArea;symmetricXz;
//     symmetricXy
// aeroFrameId is the rectangular coordinate system of the aerodynamics (+x is the flow); referenceFrameId the one in
// which the rigid body motions of the trim variables (the AeroRigidTrimVariable degrees of freedom) are expressed. Both
// are 0, the basic system, when blank. That they exist and are rectangular is a rule between cards, not checked here.
// referenceChord, referenceSpan and referenceArea are the reference chord, span and area, required and positive. The
// span is the full span even for a half model, while the area of a half model is the half area: the card cannot know
// which model it belongs to.
//
// symmetricXz and symmetricXy are the symmetry keys of the x-z and x-y planes (see `SymmetryKey.hpp` for their signs);
// the Case Control AeroSymmetryXz and AeroSymmetryXy override them.
struct AeroStaticParamsCard
{
    base::EntityId aeroFrameId = 0;
    base::EntityId referenceFrameId = 0;
    double referenceChord = 0.0;
    double referenceSpan = 0.0;
    double referenceArea = 0.0;
    std::int32_t symmetricXz = 0;
    std::int32_t symmetricXy = 0;
};

} // namespace oor::model
