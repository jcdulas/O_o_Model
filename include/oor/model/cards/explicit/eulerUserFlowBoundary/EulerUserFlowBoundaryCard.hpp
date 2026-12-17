#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/BoundaryBox.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"

#include <optional>
#include <string>
#include <string_view>

namespace oor::model
{

// One EulerUserFlowBoundary card (SOL 700): a flow boundary of an Euler mesh that a user subroutine computes. The file
// management statement ServiceConnection gives the group a name and the library of routines it holds. No other entry of
// the format
//  has this name.
//
// Record: EulerUserFlowBoundary;setId;groupName;userRoutineName;contactBodyId;meshId;meshFace;minX;maxX;minY;maxY;
//     minZ;maxZ
// setId is the number of a set of flow boundaries: several EulerUserFlowBoundary cards (and EulerFlowBoundary cards)
// may share it, and a TransientTableLoad names it as its excitationId. groupName is the group name of the
// ServiceConnection statement (required, at most eight characters) and userRoutineName the name of the user
// subroutine, ExternalFlow when blank (the standard user defined flow boundary, the only routine the format lists). The
// faces are chosen as for the other flow cards: contactBodyId (a set of ContactSegment cards), else meshFace, else the
// box. The format also calls setId unique, which does not fit a number that several cards share; the card treats it as
// a shared set number. The names are kept in capitals.
struct EulerUserFlowBoundaryCard
{
    static constexpr std::string_view DEFAULT_ROUTINE_NAME = "ExternalFlow";

    base::EntityId setId = 0; // the set of flow boundaries, shared by the cards of the set
    std::string groupName;
    std::string userRoutineName{DEFAULT_ROUTINE_NAME};
    base::EntityId contactBodyId = 0; // a set of ContactSegment cards, 0 when blank
    base::EntityId meshId = 0;        // an Euler mesh, 0 when blank
    std::optional<BoundaryFace> meshFace;
    BoundaryBox box;
};

} // namespace oor::model
