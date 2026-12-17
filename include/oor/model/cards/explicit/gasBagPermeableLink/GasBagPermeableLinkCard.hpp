#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"

#include <optional>

namespace oor::model
{

// One GasBagPermeableLink card (SOL 700): a permeable area of an EulerLagrangeCoupling or GasBag surface that is
// connected to another GasBag. The velocity of the gas through it is a linear or a tabular function of the pressure
// difference, and the gas goes from the higher pressure to the lower. A GasBagLeakage of porosityKind
// GasBagPermeableLink names it, to model the flow between two GasBags or between an Eulerian air bag and a GasBag.
//
// Record: GasBagPermeableLink;id;permeability;permeabilityTableId;flowDirection;gasBagId
// permeability is the coefficient of the linear law and permeabilityTableId the number of a table of the permeability
// against the pressure difference (a TableDynamic here); the format says that either one must be given, so the card
// refuses neither (and, like SurfacePermeability, does not refuse both). flow is the allowed direction for the GasBag
// or the coupling surface that names the card (Both when blank). gasBagId is the GasBag on the other side, required.
// The description of id calls the card a SurfacePermeability entry, which is a slip of the format: it describes this
// card.
struct GasBagPermeableLinkCard
{
    base::EntityId id = 0;                  // unique among the GasBagPermeableLink cards
    std::optional<double> permeability;     // the linear coefficient, zero or more
    base::EntityId permeabilityTableId = 0; // a TableDynamic, 0 when blank
    FlowDirection flow = FlowDirection::Both;
    base::EntityId gasBagId = 0; // the GasBag on the other side
};

} // namespace oor::model
