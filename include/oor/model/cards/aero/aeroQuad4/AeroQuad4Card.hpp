#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AeroQuad4 card: a quadrilateral element of an aerodynamic mesh, given by four aerodynamic grid points (AeroNode).
//
// Record: AeroQuad4;id;componentId;node1;node2;node3;node4
// The four grid points are different: the quadrilateral may collapse to a triangle when two of them are at the same
// place, but never by naming one point twice. componentId is the number of the aerodynamic component the element
// belongs to. No card of the model owns that number (the AeroComponent of listKind componentId lists such numbers, and
// an AeroTria3 has one too), so it is a plain ID: it is not looked up and a renumbering does not touch it.
//
// The element IDs are those of the aerodynamic mesh, shared by the AeroQuad4 and AeroTria3 cards (a check of the model,
// not of the card, reports an ID that both define). They are not the structural elements and not the aerodynamic panels
// (aerodynamic panel or body).
struct AeroQuad4Card
{
    base::EntityId id = 0;          // unique among the AeroQuad4 cards
    base::EntityId componentId = 0; // the aerodynamic component (plain ID)
    base::EntityId node1 = 0;       // AeroNode points
    base::EntityId node2 = 0;
    base::EntityId node3 = 0;
    base::EntityId node4 = 0;
};

} // namespace oor::model
