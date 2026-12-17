#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One BarShapeProp card: a simple beam property given by the dimensions of its cross-section.
//
// Record: BarShapeProp;id;matId;sectionGroup;kind;<dimensions: dimension>
//
// Only the standard section library (sections::STANDARD_SECTION_LIBRARY, the default) is known: `type` is one of its
// sections and `dims` has the number of dimensions that section takes (BarShapePropFormat::dimensionCount).
// nonStructMass comes right after the last dimension, so its field depends on the type. A DoubleBoxSection section with
// dimension5 to dimension10 blank gets the defaults (dimension5 to dimension8 equal to dimension4, dimension9 and
// dimension10 equal to dimension6), stored resolved.
struct BarShapePropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    std::string kind;           // "Rod", "Tube", "ISection", "Box", ...
    std::vector<double> dims;   // dimension1 .. dimension<n>
    double nonStructMass = 0.0; // nonstructural mass per unit length
};

} // namespace oor::model
