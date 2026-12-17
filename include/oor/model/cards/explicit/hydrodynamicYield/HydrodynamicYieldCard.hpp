#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One HydrodynamicYield card (SOL 700): the hydrodynamic yield model, a yield model whose yield stress is zero. It is
// meant for fluids, which have no shear strength. An EulerMat names it in its id field (an EulerMat with a blank id
// is hydrodynamic as well).
//
// Record: HydrodynamicYield;id
// The card has nothing but its number.
struct HydrodynamicYieldCard
{
    base::EntityId id = 0; // unique among the yield models (every yield model card shares the category)
};

} // namespace oor::model
