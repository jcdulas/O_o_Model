#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/aero/AeroSupport.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One independent degree of freedom of an AeroSplineEquation and its coefficient: the term coefficients * u(nodes,
// components) of the constraint equation.
struct AeroSplineEquationPoint
{
    base::EntityId node = 0;    // nodes: a grid point or a scalar point of the g-set
    std::int32_t component = 0; // components: the component of the displacement system, 1 to 6 for a grid point, 0 for
                                // a scalar point
    double coefficient = 0.0;   // coefficients

    [[nodiscard]] bool operator==(const AeroSplineEquationPoint&) const noexcept = default;
};

// One AeroSplineEquation card: a constraint equation that sets one component of motion of one aerodynamic box from the
// displacements of structural degrees of freedom, the way a control surface is tied to its actuator.
//
// Record: AeroSplineEquation;id;aeroPanelId;boxId;component;node1;components1;coefficient1;usage;<points: node;
//     nodeComponent;coefficient>
// The dependent value is the component of the box boxId of the aerodynamic element aeroPanelId
// (ReferenceTarget::AeroElement and ReferenceTarget::AeroBox), and it equals the sum of A * u(nodes, components) over
// the independent degrees of freedom. component is 1 to 6; which components each kind of aerodynamic panel or body
// accepts is a rule between cards (AeroLiftingPanel: 3 and 5, AeroBody: 2, 3, 5 and 6, AeroMachBoxPanel: 3,
// AeroStripPanel and AeroPistonPanel: 3, 5 and 6, a mesh of AeroNode points: 1, 2, 3, 5 and 6).
//
// The independent points are triples (nodes, components, coefficients) that start at field 5 and repeat every four
// fields: fields 5 to 7, 9 to 11, 13 to 15, ... The fourth field of each group is not used, except in the first one,
// where it is usage (field 8, PointForceLoad, Displacement or Both, Both by default). A group is complete or blank (a
// blank one is the padding of a line and is skipped); at least the first one is required. Each nodes is a grid point or
// scalar point (ReferenceTarget::ScalarOrGridPoint) of the g-set, components is 1 to 6 for a grid point and 0 for a
// scalar point (the card cannot tell which nodes is which: that is a rule between cards), and coefficients is any real.
// The points are kept in the order of the card.
struct AeroSplineEquationCard
{
    base::EntityId id = 0;
    base::EntityId aeroPanelId = 0;
    base::EntityId boxId = 0;
    std::int32_t component = 0;
    SplineUsage usage = SplineUsage::Both;
    std::vector<AeroSplineEquationPoint> points;
};

} // namespace oor::model
