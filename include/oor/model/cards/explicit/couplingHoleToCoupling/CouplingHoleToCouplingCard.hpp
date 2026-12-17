#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"

namespace oor::model
{

// One CouplingHoleToCoupling card (SOL 700): a hole in a coupling surface through which gas flows to another coupling
// surface. A GasBagLeakage of porosityKind CouplingHoleToCoupling names it (and only a GasBagLeakage does).
//
// Record: CouplingHoleToCoupling;id;holeSize;flowDirection;couplingId;matId
// cell holeSize says how the gas that crosses the hole is computed: Small (the hole is no larger than the Euler mesh:
// one dimensional flow through an orifice) or Large (a hole larger than the mesh: the velocity method of an Eulerian
// air bag); Small when blank. flow is the allowed direction into the EulerLagrangeCoupling that names the card (Both
// when blank). couplingId is the EulerLagrangeCoupling on the other side of the hole, required. matId is the EulerMat
// of the gas that is transported, used only when the hole joins a GasBag with the multi-material Euler solver and
// holeSize is Large: blank otherwise.
struct CouplingHoleToCouplingCard
{
    base::EntityId id = 0; // unique among the CouplingHoleToCoupling cards
    HoleSize size = HoleSize::Small;
    FlowDirection flow = FlowDirection::Both;
    base::EntityId couplingId = 0; // the EulerLagrangeCoupling on the other side
    base::EntityId matId = 0;      // an EulerMat, 0 when blank
};

} // namespace oor::model
