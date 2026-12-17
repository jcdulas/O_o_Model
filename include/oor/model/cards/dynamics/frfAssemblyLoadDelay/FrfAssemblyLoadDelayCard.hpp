#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/dynamics/FrfComponentReference.hpp"

#include <cstdint>

namespace oor::model
{

// One FrfAssemblyLoadDelay card: the time delay of a dynamic load on one degree of freedom of an FRF component, in an
// FRF based assembly (FBA). It plays the part of a DynamicLoadDelay card there (the program turns each into an
// equivalent delay), and the DynamicLoadDelay field of a FreqResponseLoadRealImag, a
// FreqResponseLoadAmplitudePhase and an AcousticSourceLoad names it by its id.
//
// Record: FrfAssemblyLoadDelay;id;frfComponent;pointId;components;delay
// id is a set ID shared by the cards of the set, as that of a DynamicLoadDelay. The component is the ID of a
// FrfComponent or its name (a whole number is an ID, anything else a name); pointId is a grid or scalar point of that
// component's own model, a plain number never looked up. components is one component: 1 to 6 for a grid point, 0 or
// blank for a scalar point. delay is the time delay, any real. Unlike a DynamicLoadDelay, a card holds one group only.
struct FrfAssemblyLoadDelayCard
{
    base::EntityId id = 0;
    FrfComponentRef frfComponent;
    base::EntityId pointId = 0;
    std::int32_t components = 0;
    double delay = 0.0;

    [[nodiscard]] bool operator==(const FrfAssemblyLoadDelayCard&) const noexcept = default;
};

} // namespace oor::model
