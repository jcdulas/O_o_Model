#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One AxisymConeRing card: a ring of a conical shell model (an axisymmetric structure described by harmonics). The card
// needs an AxisymConeControl card in the deck, which is a rule between cards.
//
// Record: AxisymConeRing;id;radius;zCoord;permanentConstraints
//
// The ID is in the node ID space: the format asks it to be unique among the AxisymConePoint, AxisymConeRing and
// AxisymConeSector numbers, and an AxisymConePoint shares the space with it. An AxisymConeSector, which is typed apart
// (its own numbers), is the rule between cards. A Case Control SetDefinition names the ring by ID + 1000000 * (harmonic
// + 1), which is not a number of this card.
//
// radius is the radius (above zero) and zCoord the axial position of the ring. permanentConstraints holds the permanent
// single-point constraints as digits of 1 to 6 without repeats (the library keeps them in ascending order, 0 for none);
// every harmonic of the ring loses those degrees of freedom.
struct AxisymConeRingCard
{
    base::EntityId id = 0;
    double radius = 0.0;
    double zCoord = 0.0;
    std::int32_t permanentConstraints = 0; // 0 = no permanent constraint
};

} // namespace oor::model
