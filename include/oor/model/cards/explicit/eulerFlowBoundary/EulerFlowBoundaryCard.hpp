#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/BoundaryBox.hpp"
#include "oor/model/cards/explicit/EulerFlowBoundaryProperty.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"

#include <cstddef>
#include <optional>
#include <vector>

namespace oor::model
{

// One EulerFlowBoundary card (SOL 700): a flow boundary of an Euler mesh with the properties of the material at the
// boundary. Material properties it does not define are those of the element next to the boundary. No other entry of the
// format has this name.
//
// Record: EulerFlowBoundary;setId;contactBodyId;meshId;meshFace;minX;maxX;minY;maxY;minZ;maxZ;propertyKind1;
//     propertyValue1;propertyKind2;propertyValue2;propertyKind3;propertyValue3;propertyKind4;propertyValue4;
//     propertyKind5;propertyValue5
// setId is the number of a set of flow boundaries: several EulerFlowBoundary cards share it, and a TransientTableLoad
// names it as its excitationId (which then leaves its tableId blank). The faces are chosen in one of three ways, which
// exclude each other in this order: contactBodyId, the number of a set of ContactSegment cards; else meshFace, one of
// the six faces of the mesh box; else the box minX to maxZ on the boundary of the mesh. A choice that is outranked is
// kept as given. mesh is the Euler mesh, used only when several exist and contactBodyId is blank (a blank mesh means
// all of them). The box has the defaults and the shape of BoundaryBox. The propertyKind<i> and propertyValue<i> pairs
// (at most five) define the properties: Material (an EulerMat), VelocityX, VelocityY, VelocityZ, Pressure, Density and
// SpecificInternalEnergy (numbers), EulerFlowBoundary (In, Out, Both or Symmetry, Both when blank: how the material may
// cross the boundary) and EulerHydrostaticPreset (an EulerHydrostaticPreset). The pairs are kept in the order written,
// and a pair whose two fields are blank is not a property. The card does not check that a type is given once, which the
// format does not say either, nor its advice against giving the pressure and the velocity together.
struct EulerFlowBoundaryCard
{
    static constexpr std::size_t MAX_PROPERTIES = 5;

    base::EntityId setId = 0;         // the set of flow boundaries, shared by the cards of the set
    base::EntityId contactBodyId = 0; // a set of ContactSegment cards, 0 when blank
    base::EntityId meshId = 0;        // an Euler mesh, 0 when blank
    std::optional<BoundaryFace> meshFace;
    BoundaryBox box;
    std::vector<EulerFlowBoundaryProperty> properties;
};

} // namespace oor::model
