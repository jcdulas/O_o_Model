#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One SolidPropHyperelastic card: the property of a fully nonlinear hyperelastic solid element.
//
// Record: SolidPropHyperelastic;id;matId;stressLocation
//
// stressLocation is the location of the stress and strain output, Node (the default) or Gauss.
struct SolidPropHyperelasticCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    bool gaussOutput = false; // stressLocation = Gauss (true) or Node (false)
};

} // namespace oor::model
