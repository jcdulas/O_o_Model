#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace oor::model
{

// The cover field of an OccupantSegment: whether SOL 700 also generates the cover (the shell elements of coverPropId)
// of the contact ellipsoid of the segment. The format gives no list of words; Yes and No are what the name of the field
// suggests, and the ExplicitParam flags of the occupant output use the same two words.
enum class OccupantSegmentCover : std::uint8_t
{
    Yes,
    No
};
inline constexpr std::array<std::string_view, 2> OCCUPANT_SEGMENT_COVER_WORDS{"Yes", "No"};

// One OccupantSegment card (SOL 700): the position and orientation of one segment of the dummy of an external occupant
// model, which replace those of the node.2 and node.3 entries of its input file, and the numbers SOL 700 uses to
// generate a Bulk Data file that draws the segment (grid points, the contact ellipsoid with its cover, the joints it
// hangs on).
//
// Record: OccupantSegment;id;segmentName;cover;elemCount;firstNodeId;firstElemId;matId;coverPropId;orientationNode;
//     node1;node2;node3;elemId1;elemId2;elemId3;centerOfGravityPropId
// The format describes ID, segmentName and orientationNode to node3 only. segmentName is the name of the segment in the
// first field of a B.2 entry of the occupant input file. orientationNode is the origin of the segment system, node1,
// node2 and node3 are on its x, y and z axes: they are grid points of the model and the format marks them as required.
// For the other fields the card is typed from their names and a common deck: elemCount is a count of elements,
// firstNodeId and firstElemId are the first numbers of the grid points and elements to generate, matId is the material,
// coverPropId the property of the cover and centerOfGravityPropId the property of the center of gravity element that
// all the generated elements get, elemId1 to elemId3 are numbers of generated elements. None of these names a card the
// deck must hold (SOL 700 creates them), so none is a reference, and any may be blank.
struct OccupantSegmentCard
{
    base::EntityId id = 0;                      // unique among the OccupantSegment cards
    std::string name;                           // the segment in the occupant input file, upper case
    std::optional<OccupantSegmentCover> cover;  // blank: not given
    base::EntityId elemCount = 0;               // 0 when blank
    base::EntityId firstNodeId = 0;             // 0 when blank
    base::EntityId firstElemId = 0;             // 0 when blank
    base::EntityId matId = 0;                   // 0 when blank
    base::EntityId coverPropId = 0;             // 0 when blank
    std::array<base::EntityId, 4> grids = {};   // orientationNode to node3: grid points of the model
    std::array<base::EntityId, 3> elemIds = {}; // elemId1 to elemId3, 0 when blank
    base::EntityId centerOfGravityPropId = 0;   // 0 when blank
};

} // namespace oor::model
