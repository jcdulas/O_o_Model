#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// One AcousticBarrierProp card: the property of an AcousticBarrierHexa acoustic barrier element.
//
// Record: AcousticBarrierProp;id;backingMass;septumMass;resonanceFrequency;resonanceStiffness
// backingMass and septumMass are the masses per unit area of the backing and of the septum. Exactly one of
// resonanceFrequency (the resonant frequency of the sandwich in hertz) and resonanceStiffness (its resonant stiffness)
// is given.
struct AcousticBarrierPropCard
{
    base::EntityId id = 0;
    double backingMass = 0.0;
    double septumMass = 0.0;
    std::optional<double> resonanceFrequency;
    std::optional<double> resonanceStiffness;
};

} // namespace oor::model
