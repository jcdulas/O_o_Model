#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/BoundaryBox.hpp"
#include "oor/model/cards/explicit/EulerFlowBoundaryProperty.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"

#include <cstdint>
#include <optional>

namespace oor::model
{

// One EulerCyclicFlowBoundary card (SOL 700): a cyclic (periodic) flow boundary of an Euler mesh. What flows out of
// this boundary comes in through the boundary of the card named by pairedBoundaryId, and the other way round. No other
// entry of the format has this name.
//
// Record: EulerCyclicFlowBoundary;id;contactBodyId;flowType;meshId;meshFace;pairedBoundaryId;minX;maxX;minY;maxY;
//     minZ;maxZ;method;tableId
// id numbers the card, flowType (In, Out or Both) and pairedBoundaryId are required. The cards come in pairs: the id of
// one is the pairedBoundaryId of the other (the format says so, and the pair is not checked by the card: a check of the
// whole model could). pairedBoundaryId names an EulerCyclicFlowBoundary, a card type that has no category of its own,
// so it is a plain ID that is neither visited nor looked up. The faces are chosen as for the other flow cards:
// contactBodyId (a set of ContactSegment cards), else meshFace, else the box. method (1 when blank) says how the
// properties and the pressure are carried from one boundary to the other: 1 both one to one, 2 the material flow one to
// one and the pressure from the elements, 3 the inflow is the average of the outflow and the pressure comes from the
// elements. tableId is the TableDynamic of a time dependent factor on the inflow, 0 when not used. The format is not
// consistent about where pairedBoundaryId is (field 3 or 4 in places, field 6 behind flowType, meshId and meshFace in
// the layout); the card follows the layout. The format also ties the card to a TransientTableLoad through a loadSetId
// that this card does not have, so the id is taken as the number a TransientTableLoad excites.
struct EulerCyclicFlowBoundaryCard
{
    static constexpr std::int32_t DEFAULT_METHOD = 1;
    static constexpr std::int32_t LAST_METHOD = 3;

    base::EntityId id = 0;            // unique among the EulerCyclicFlowBoundary cards
    base::EntityId contactBodyId = 0; // a set of ContactSegment cards, 0 when blank
    FlowBoundaryType type = FlowBoundaryType::Both;
    base::EntityId meshId = 0; // an Euler mesh, 0 when blank
    std::optional<BoundaryFace> meshFace;
    base::EntityId pairedBoundaryId = 0; // the id of the other EulerCyclicFlowBoundary of the pair
    BoundaryBox box;
    std::int32_t method = DEFAULT_METHOD;
    base::EntityId tableId = 0; // a TableDynamic, 0 when blank
};

} // namespace oor::model
