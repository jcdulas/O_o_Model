#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"

namespace oor::model
{

// One CouplingHoleToGasBag card (SOL 700): a hole in an EulerLagrangeCoupling or GasBag (sub)surface that is connected
// to another GasBag, to model the flow between two air bags (two GasBags, a GasBag and an Eulerian air bag, or two
// Eulerian air bags). A GasBagLeakage of porosityKind CouplingHoleToGasBag names it.
//
// Record: CouplingHoleToGasBag;id;holeSize;flowDirection;gasBagId;matId
// cell holeSize is the flow method (Small when blank: one dimensional flow through an orifice; Large: the velocity
// method of an Eulerian air bag), flowDirection the allowed direction into the GasBag or coupling surface that names
// the card (Both when blank). gasBagId is the GasBag on the other side of the hole, required. matId is the EulerMat of
// the gas of that GasBag, used only when it meets an Eulerian air bag of the multi-material solver with holeSize Large:
// blank otherwise.
struct CouplingHoleToGasBagCard
{
    base::EntityId id = 0; // unique among the CouplingHoleToGasBag cards
    HoleSize size = HoleSize::Small;
    FlowDirection flow = FlowDirection::Both;
    base::EntityId gasBagId = 0; // the GasBag on the other side
    base::EntityId matId = 0;    // an EulerMat, 0 when blank
};

} // namespace oor::model
