#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/dynamics/FrfComponentReference.hpp"

#include <cstdint>

namespace oor::model
{

// One FrfAssemblyLoadPhase card: the phase lead of a dynamic load on one degree of freedom of an FRF component, in an
// FRF based assembly (FBA). It plays the part of a DynamicLoadPhase card there (the program turns each into an
// equivalent DynamicLoadPhase), and the DynamicLoadPhase field of a FreqResponseLoadRealImag, a
// FreqResponseLoadAmplitudePhase and an AcousticSourceLoad names it by its id.
//
// Record: FrfAssemblyLoadPhase;id;frfComponent;pointId;components;phase
// id is a set ID shared by the cards of the set, as that of a DynamicLoadPhase. The component is the ID of a
// FrfComponent or its name (a whole number is an ID, anything else a name); pointId is a grid or scalar point of that
// component's own model, a plain number never looked up (the format's description names it pointId<i>, a leftover from
// the DynamicLoadPhase card that has several groups: this card holds one). components is one component: 1 to 6 for a
// grid point, 0 or blank for a scalar point. phase is the phase lead, any real.
struct FrfAssemblyLoadPhaseCard
{
    base::EntityId id = 0;
    FrfComponentRef frfComponent;
    base::EntityId pointId = 0;
    std::int32_t components = 0;
    double phase = 0.0;

    [[nodiscard]] bool operator==(const FrfAssemblyLoadPhaseCard&) const noexcept = default;
};

} // namespace oor::model
