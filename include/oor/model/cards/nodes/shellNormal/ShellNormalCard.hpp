#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/base/math/Vec3.hpp"

namespace oor::model
{

// One ShellNormal card: the surface normal vector at a grid point, for the shell elements there or for the side of one
// of them where the surface folds. It overrides any grid point normal that the ShellNormal parameter generates; an
// element that is no shell ignores it.
//
// Card layout:
//   ShellNormal  GID  CID  N1  N2  N3  EID
//
// GID is the grid point, CID the coordinate system of the components (0, the default, is the basic system) and N1, N2
// and N3 the components, which need not make a unit vector; a blank one is 0.0. In a cylindrical or spherical system
// the components are in the tangent system at the grid point. EID, optional, is a shell element at the grid point:
// the normal is then that of the side of that element, where the surface folds at the grid point and has one normal
// on each side. Blank (0), the normal is that of every shell at the grid point. A grid point has one card, or one
// card for each of its sides.
struct ShellNormalCard
{
    base::EntityId nodeId = 0;
    base::EntityId frameId = 0;   // 0 = the basic coordinate system
    base::Vec3 normal;            // N1 N2 N3 in the system CID
    base::EntityId elementId = 0; // 0 = every shell at the grid point
};

} // namespace oor::model
