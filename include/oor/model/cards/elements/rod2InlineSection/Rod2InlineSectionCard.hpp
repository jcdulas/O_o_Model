#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One Rod2InlineSection card: a rod element with its own area and torsional constant, no property entry.
//
// Record: Rod2InlineSection;id;node1;node2;matId;area;torsionConstant;torsionStressCoefficient;nonStructMass
//
// area, torsionConstant, torsionStressCoefficient and nonStructMass are blank (0.0) when the card gives no value.
struct Rod2InlineSectionCard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 2> nodes = {};
    base::EntityId matId = 0;              // the material (an IsoMat in structural problems)
    double area = 0.0;                     // area of the rod
    double torsionConstant = 0.0;          // torsional constant
    double torsionStressCoefficient = 0.0; // coefficient for torsional stress
    double nonStructMass = 0.0;            // nonstructural mass per unit length
};

} // namespace oor::model
