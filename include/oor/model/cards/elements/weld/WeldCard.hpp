#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

namespace oor::model
{

// One Weld card: a weld or fastener between two surface patches, a point and a patch, or two points. What the
// card holds depends on kind (field 4):
//   PartPatch, ElemPatch, ElemIdPatch: patchIdA and patchIdB, which are ShellProp properties (PartPatch) or shell
//     elements, and locationX, locationY, locationZ (not for ElemIdPatch)
//   NodeIdPatch: patchShapes and the grid points nodeA1 to nodeA8 and nodeB1 to nodeB8
//   AlignedNodes: nodeA and nodeB only
//
// `patchIdA`/`patchIdB` hold the properties or the shells; they and the members of the other formats stay at their
// blank value when the format does not use them. A blank matFrameId is -1 (the format default). spotNode, nodeA, nodeB,
// patchIdB (ElemIdPatch: a point-to-patch connection) and the list entries may be blank (0).
struct WeldCard
{
    static constexpr double NO_COORDINATE = std::numeric_limits<double>::quiet_NaN();
    static constexpr base::EntityId NO_MAT_FRAME_ID = -1;
    static constexpr std::size_t GRID_COUNT = 8;

    base::EntityId id = 0;
    base::EntityId propId = 0;
    base::EntityId spotNode = 0;
    std::string kind = "PartPatch"; // PartPatch, ElemPatch, ElemIdPatch, NodeIdPatch or AlignedNodes
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;
    std::string patchShapes; // NodeIdPatch only: QuadQuadPatch, QuadTriaPatch, TriaTriaPatch, TriaQuadPatch, QuadPatch
                             // or TriaPatch; empty otherwise
    base::EntityId matFrameId = NO_MAT_FRAME_ID;
    base::EntityId patchIdA = 0;                                                    // propIdA or shellIdA
    base::EntityId patchIdB = 0;                                                    // propIdB or shellIdB
    std::array<double, 3> location = {NO_COORDINATE, NO_COORDINATE, NO_COORDINATE}; // locationX locationY locationZ
    std::array<base::EntityId, GRID_COUNT> patchNodesA = {};                        // NodeIdPatch: nodeA1 to nodeA8
    std::array<base::EntityId, GRID_COUNT> patchNodesB = {};                        // NodeIdPatch: nodeB1 to nodeB8

    [[nodiscard]] bool hasLocation() const noexcept
    {
        return !std::isnan(location[0]) || !std::isnan(location[1]) || !std::isnan(location[2]);
    }
};

} // namespace oor::model
