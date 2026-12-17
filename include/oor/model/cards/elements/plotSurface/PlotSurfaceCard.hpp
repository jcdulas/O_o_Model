#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One PlotSurface card: a surface element that is only drawn, the mesh of the surface of a 3-D model (the structure and
// cavity models of an acoustic analysis, the trim component surfaces of a PEM job).
//
// Record: PlotSurface;id;nodeId1;nodeId2;nodeId3;nodeId4;nodeId5;nodeId6;nodeId7;nodeId8
// The element has 3, 4, 6 or 8 grid points, in the order of the ShellTria3, the ShellQuad4, the ShellTria6 and the
// ShellQuad8: the corners first, then the mid-side points. The grid points are listed from the first with no blank
// between them, so the number of points is that of the first blank field, and the card refuses 1, 2, 5 or 7 points, a
// blank in the list and a repeated point. The format gives the id no range. The element takes no part in the analysis
// and behaves as a PlotLine2: its ID is in a space of its own (it is not a structural element: a deck may reuse the ID
// of one), and a TypedIdList names it by ID, as the trim component of a TrimComponentCoupling does.
struct PlotSurfaceCard
{
    static constexpr std::size_t MAX_GRIDS = 8;

    base::EntityId id = 0;
    std::array<base::EntityId, MAX_GRIDS> grids = {}; // nodeId1 to nodeId8, 0 after the last grid point of the element

    // The number of grid points: the length of the run of positive IDs from the first one.
    [[nodiscard]] std::size_t gridCount() const noexcept
    {
        std::size_t count = 0;
        while (count < MAX_GRIDS && grids[count] > 0)
            ++count;
        return count;
    }
};

} // namespace oor::model
