#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One RodProp card: the property of a rod element.
//
// Record: RodProp;id;matId;area;torsionConstant;torsionStressCoefficient;nonStructMass
struct RodPropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    double area = 0.0;              // area
    double torsion = 0.0;           // torsionConstant
    double stressCoefficient = 0.0; // torsionStressCoefficient
    double nonStructMass = 0.0;
};

} // namespace oor::model
