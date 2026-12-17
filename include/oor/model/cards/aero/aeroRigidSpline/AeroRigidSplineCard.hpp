#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/aero/AeroSupport.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <cstddef>
#include <vector>

namespace oor::model
{

// One AeroRigidSpline card: a rigid body spline that moves the boxes (or the aerodynamic grid points) of an AeroBoxList
// like a rigid body whose motion is given by six structural degrees of freedom, whatever the aerodynamic geometry is.
//
// Record: AeroRigidSpline;id;aeroPanelId;aeroBoxListId;usage;node1;components1;node2;components2;node3;components3;
//     node4;components4;node5;components5;node6;components6
// id is the number of the spline, in the category AeroSpline with AeroSurfaceSpline, AeroBeamSpline, their BoxList
// forms, AeroSplineEquation, AeroFiniteSurfaceSpline, AeroFiniteBeamSpline (unique per card type, a check compares the
// types). aeroPanelId (ReferenceTarget::AeroElement) is the aerodynamic component that defines the
// interpolation surface and may be blank: the format takes a positive integer or a blank. AeroBoxList
// (ReferenceTarget::AeroList) lists the boxes, or the aerodynamic grid points of an AeroNode mesh, or the grid points
// of a Mach box AeroFactorList. usage is PointForceLoad, Displacement or Both, Both when blank.
//
// The up to six (grid point, components) pairs are kept in the order of the card, each as a DofPair (the components are
// the digits of components<i> in ascending order). A pair that is blank on both fields is padding and is dropped. The
// format says the pairs select exactly six degrees of freedom, so the digits of all the components<i> together are six;
// that the six must make a statically determinate support is a property of the structure and is not checked here.
struct AeroRigidSplineCard
{
    static constexpr std::size_t MAX_PAIRS = 6;
    static constexpr int TOTAL_COMPONENTS = 6;

    base::EntityId id = 0;
    base::EntityId aeroPanelId = 0;
    base::EntityId aeroBoxListId = 0;
    SplineUsage usage = SplineUsage::Both;
    std::vector<DofPair> dofs;
};

} // namespace oor::model
