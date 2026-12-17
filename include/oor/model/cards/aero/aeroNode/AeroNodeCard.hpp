#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AeroNode card: a grid point of an aerodynamic mesh that the AeroQuad4 and AeroTria3 cards connect. The point has
// nothing to do with the structural grid points (Node): its own ID space is the one of the AeroNode cards.
//
// Record: AeroNode;id;positionFrameId;xCoord1;xCoord2;xCoord3;displacementFrameId;scaleId
// The point is at (xCoord1, xCoord2, xCoord3) in the coordinate system positionFrameId (the meaning of the three
// numbers depends on the type of positionFrameId, as for a Node); the degrees of freedom of the point are in the system
// displacementFrameId. A zero or blank positionFrameId or displacementFrameId is the basic system. A point that names
// an AeroNodeScale through scaleId has its coordinates scaled first and transformed to the basic system afterwards.
//
// The format gives no default for xCoord1, xCoord2 and xCoord3, but points the reader to the Node entry for their
// meaning: a blank one is read as 0.0 (as on a Node), and the card always writes the three of them. The AeroNode,
// AeroTria3, AeroQuad4 and AeroNodeScale cards describe an aerodynamic mesh in a portable form; no aerodynamics are
// built on it.
struct AeroNodeCard
{
    base::EntityId id = 0;              // unique among the AeroNode cards
    base::EntityId positionFrameId = 0; // the system of xCoord1, xCoord2 and xCoord3 (0: basic)
    double xCoord1 = 0.0;
    double xCoord2 = 0.0;
    double xCoord3 = 0.0;
    base::EntityId displacementFrameId = 0; // the system of the degrees of freedom (0: basic)
    base::EntityId scaleId = 0;             // an AeroNodeScale, 0 for none
};

} // namespace oor::model
