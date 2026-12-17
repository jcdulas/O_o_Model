#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AeroGust card: a stationary vertical gust for the aeroelastic response analyses, selected by the Case Control
// command AeroGust = id.
//
// Record: AeroGust;id;dynamicLoadId;gustScale;gustOriginX;velocity
// The gust angle at the streamwise position X and time t is gustScale times the function of the load dynamicLoadId at
// the time t - (X - gustOriginX) / velocity: the gust reaches the reference point gustOriginX at the time the function
// says and travels at the velocity of the vehicle. dynamicLoadId is the set ID of a TransientTableLoad or
// TransientFormulaLoad or FreqResponseLoadRealImag or FreqResponseLoadAmplitudePhase (the time or frequency
// dependence). gustScale is the gust velocity over the forward velocity, any number but zero; a random analysis takes 1
// / velocity and puts the rms value in the TableGustSpectrum. gustOriginX is a coordinate of the aerodynamic system and
// has no default, so all five fields are required.
//
// velocity must equal the velocity of the AeroUnsteadyParams card and gustOriginX and velocity may not change between
// the subcases of a run: rules between cards, not checked here. velocity is a positive real that, unlike the velocity
// of the AeroUnsteadyParams card, may not be left blank, so it is required here.
struct AeroGustCard
{
    base::EntityId id = 0;
    base::EntityId dynamicLoadId = 0; // the set ID of a TransientTableLoad or TransientFormulaLoad or
                                      // FreqResponseLoadRealImag or FreqResponseLoadAmplitudePhase
    double gustScale = 0.0;           // not zero
    double gustOriginX = 0.0;
    double velocity = 0.0; // positive
};

} // namespace oor::model
