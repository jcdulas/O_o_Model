#pragma once

#include "oor/base/math/Vec3.hpp"

#include <span>

// The volume of the solid elements, by the isoparametric rule: the integral of the Jacobian determinant of the mapping
// that the shape functions of the element define, by Gauss quadrature exact for the polynomial degree of the
// determinant. A mid-side node that is missing (NaN) is placed at the middle of its edge, so that an element given with
// its corners only is the one with straight edges. The element must be positively oriented for the sign of the result
// to be positive: the absolute value is returned.

namespace oor::analysis::detail
{

// Four corners and up to six mid-side nodes, in the order of the SolidTetra card: node1..G4, then node5 (node1-node2),
// node6 (node2-node3), node7 (node3-node1), node8 (node1-node4), node9 (node2-node4), node10 (node3-node4). `points`
// has 4 or 10 entries.
[[nodiscard]] double tetrahedronVolume(std::span<const base::Vec3> points);

// Six corners (node1..G3 one triangle, node4..G6 the other, node4 above node1) and up to nine mid-side nodes: node7
// (node1-node2), node8 (node2-node3), node9 (node3-node1), node10 (node1-node4), node11 (node2-node5), node12
// (node3-node6), node13 (node4-node5), node14 (node5-node6), node15 (node6-node4). 6 or 15 entries.
[[nodiscard]] double wedgeVolume(std::span<const base::Vec3> points);

// Eight corners (node1..G4 one face, node5..G8 the opposite one, node5 opposite node1) and up to twelve mid-side nodes:
// node9 (node1-node2), node10 (node2-node3), node11 (node3-node4), node12 (node4-node1), node13 (node1-node5), node14
// (node2-node6), node15 (node3-node7), node16 (node4-node8), node17 (node5-node6), node18 (node6-node7), node19
// (node7-node8), node20 (node8-node5). 8 or 20 entries.
[[nodiscard]] double hexahedronVolume(std::span<const base::Vec3> points);

// Five corners (node1..G4 the base, node5 the apex) and up to eight mid-side nodes: node6..G9 on the base edges
// node1-node2, node2-node3, node3-node4, node4-node1 and node10..G13 on the edges node1-node5, node2-node5,
// node3-node5, node4-node5. 5 or 13 entries. The pyramid is the hexahedron whose top face is collapsed to the apex.
[[nodiscard]] double pyramidVolume(std::span<const base::Vec3> points);

// The Jacobian determinant of the isoparametric mapping at the corners and at the centre of the element, in the
// reference coordinates the volume rule integrates in (the cube [-1, 1]^3 for the hexahedron, the pyramid as its
// collapsed form, L2 L3 L4 for the tetrahedron, L1 L2 and zeta in [-1, 1] for the wedge), so that for a straight-edged
// element with a uniform mapping the determinant times the volume of the reference element is the volume. Positive for
// an element connected as the format draws it, negative where the mapping is inverted. The corners come in the order of
// the card, then the centre: 4 + 1 samples for the tetrahedron, 6 + 1 for the wedge, 8 + 1 for the hexahedron, only the
// 4 corners of the base for the pyramid (its apex is a singular point of the mapping and its centre is not comparable
// with the corners). The point lists are those of the volume functions above.
void tetrahedronJacobians(std::span<const base::Vec3> points, double (&out)[5]);
void wedgeJacobians(std::span<const base::Vec3> points, double (&out)[7]);
void hexahedronJacobians(std::span<const base::Vec3> points, double (&out)[9]);
void pyramidJacobians(std::span<const base::Vec3> points, double (&out)[4]);

} // namespace oor::analysis::detail
