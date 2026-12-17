#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/dynamics/FrfComponentReference.hpp"

#include <cstdint>

namespace oor::model
{

// One FrfAssemblyLoadScale card: the scale factor of a dynamic load on one degree of freedom of an FRF component, in an
// FRF based assembly (FBA). It plays the part of a DynamicLoadScale card there (the program turns each into an
// equivalent DynamicLoadScale), and the excitationId field of a FreqResponseLoadRealImag, a
// FreqResponseLoadAmplitudePhase and an AcousticSourceLoad names it by its id.
//
// Record: FrfAssemblyLoadScale;id;frfComponent;pointId;components;scaleFactor
// id is a set ID shared by the cards of the set, as that of a DynamicLoadScale. The component is the ID of a
// FrfComponent or its name (a whole number is an ID, anything else a name). The format marks componentName optional on
// this card only, but its layout has one frfComponent/COMPNAME field and its description of frfComponent says nothing
// of a default, so the card reads both forms like the other FRF cards and requires one of the two. pointId is a grid or
// scalar point of that component's own model, a plain number never looked up. components is one component: 1 to 6 for a
// grid point, 0 or blank for a scalar point. scaleFactor is the scale factor, any real. Unlike a DynamicLoadScale, a
// card holds one group only.
struct FrfAssemblyLoadScaleCard
{
    base::EntityId id = 0;
    FrfComponentRef frfComponent;
    base::EntityId pointId = 0;
    std::int32_t components = 0;
    double scaleFactor = 0.0;

    [[nodiscard]] bool operator==(const FrfAssemblyLoadScaleCard&) const noexcept = default;
};

} // namespace oor::model
