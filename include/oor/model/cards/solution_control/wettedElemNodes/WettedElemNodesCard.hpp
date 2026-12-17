#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace oor::model
{

// The shape of a wetted element given by its grid points.
enum class WettedElementType : std::uint8_t
{
    Tria3,
    Tria6,
    Quad4,
    Quad8,
    Line2,
    Line3,
};

// The words of kind, in the order of the enumeration.
inline constexpr std::array<std::string_view, 6> WETTED_ELEMENT_WORDS{"Tria3Shape", "Tria6Shape", "Quad4Shape",
                                                                      "Quad8Shape", "Line2Nodes", "Line3Nodes"};

// The number of grid points each shape has, in the order of the enumeration.
inline constexpr std::array<std::size_t, 6> WETTED_ELEMENT_GRID_COUNTS{3, 6, 4, 8, 2, 3};

[[nodiscard]] constexpr std::size_t gridCountOf(WettedElementType type) noexcept
{
    return WETTED_ELEMENT_GRID_COUNTS[static_cast<std::size_t>(type)];
}

// One WettedElemNodes card (SOL 400): a wetted element of an external fluid-structure simulation, given by its shape
// and its grid points.
//
// Record: WettedElemNodes;id;kind;node1;node2;node3;node4;node5;node6;node7;node8
// kind is required (no default) and is one of Tria3Shape, Tria6Shape, Quad4Shape, Quad8Shape, Line2Nodes and
// Line3Nodes; the grid points follow on the continuation line. No grid point has a default, so the card has exactly as
// many as its shape (3, 6, 4, 8, 2 and 3 in the order above): the format does not state the count, the shape does, and
// a Quad8Shape with its mid-side points left blank is refused. The grid points fill the fields from the ninth with no
// gap.
//
// The id is a number that a WettedSurface names; it shares its space with the WettedElemSide cards (see
// WettedElemSideCard), each type unique on its own (IdSpace::PerCardType, category WettedElement).
struct WettedElemNodesCard
{
    base::EntityId id = 0;
    WettedElementType type = WettedElementType::Tria3;
    std::vector<base::EntityId> grids; // nodes to node<n>, n from the type
};

} // namespace oor::model
