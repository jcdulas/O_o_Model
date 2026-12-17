#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/core/Model.hpp"

#include <vector>

namespace oor::analysis
{

// What a HeatSurfaceSide side number means for the conduction element it names.
enum class SurfaceSide
{
    Valid,      // the element has this side
    NoSuchSide, // the element has fewer sides (a tetrahedron has four, a prism five, a rod three)
    NotNumbered // this library has no side numbering for the element type (it gives the surface no geometry)
};

// The side `side` of the element at `element`, with the numbering of the format: the faces of the
// solids, the top, the edges and the bottom of a shell, the linear side and the two ends of a rod, tube, bar or beam.
[[nodiscard]] SurfaceSide surfaceSideOf(const model::Model& model, model::CardLocation element, int side);

// The kind of surface a heat transfer surface element is.
enum class SurfaceKind
{
    None, // not a surface element, or one whose element or side is missing
    Area, // a face: HeatSurfaceNodes AreaTria3 to AreaQuad8, a face of a solid, the top or bottom of a shell
    // a segment or a surface of revolution: HeatSurfacePointOrLine Line, EllipticCylinder, ForcedConvectionTube, Tube,
    // HeatSurfaceNodes ReversedNormal, an edge of a shell, a rod
    Line,
    Point // a point: HeatSurfacePointOrLine Point, the end of a rod
};

// What a surface element covers: its kind and the grid points of its surface, the corners first (a HeatSurfaceNodes:
// node1 to node4 and the mid-side points it has; a HeatSurfacePointOrLine: node1 and node2; a HeatSurfaceSide: the
// corners of the side of the conduction element, in the order of the format side). `corners` is how many of `nodes` are
// corners (3 for AreaTria3 and AreaTria6, 4 for AreaQuad4 and AreaQuad8, 2 for a line, 1 for a point).
struct SurfaceDescription
{
    SurfaceKind kind = SurfaceKind::None;
    std::vector<base::EntityId> nodes;
    std::size_t corners = 0;
};

// The description of the HeatSurfaceSide, HeatSurfaceNodes or HeatSurfacePointOrLine at `surface` (a SurfaceDescription
// of kind None for another card, or for a HeatSurfaceSide whose conduction element or side does not exist).
[[nodiscard]] SurfaceDescription describeSurface(const model::Model& model, model::CardLocation surface);

} // namespace oor::analysis
