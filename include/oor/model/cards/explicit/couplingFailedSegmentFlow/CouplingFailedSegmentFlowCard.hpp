#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// One CouplingFailedSegmentFlow card (SOL 700): the state of the surroundings that flows through a segment of a
// coupling surface after the segment fails (the structure that carries it breaks). An EulerLagrangeCoupling names it in
// its CouplingFailedSegmentFlow field. It is used with the fast coupling algorithm in its failure form
// (ExplicitParam,FASTCOUP,,FailureCriterion).
//
// Record: CouplingFailedSegmentFlow;id;density;specificEnergy;xVelocity;yVelocity;zVelocity;pressure;matId
// density, specificEnergy, the three velocities and pressure are the surrounding density, specific internal energy,
// velocity components and pressure. Each may be blank, and none has a default on the card: the solver takes the
// reference density of the EulerMat for a blank density and zero for the others (the Roe solver wants at least one of
// them and a blank pressure), so a blank is kept as a blank (None in Python). matId is the EulerMat of the
// multi-material Euler solver, 0 when blank. The format describes zVelocity as the "x-velocity" in its description; it
// is the z component.
struct CouplingFailedSegmentFlowCard
{
    base::EntityId id = 0;         // unique among the CouplingFailedSegmentFlow cards
    std::optional<double> density; // greater than zero when given
    std::optional<double> specificEnergy;
    std::optional<double> xVelocity;
    std::optional<double> yVelocity;
    std::optional<double> zVelocity;
    std::optional<double> pressure;
    base::EntityId matId = 0; // an EulerMat, 0 when blank
};

} // namespace oor::model
