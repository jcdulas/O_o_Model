#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One cross-section of a BeamShapeProp: end A, an intermediate station or end B.
struct BeamShapePropStation
{
    // X/XB: distance from end A over the length of the element (0.0 at end A, 1.0 at end B)
    double stationRatio = 0.0;
    bool stressOutput = true;   // stressOutput: Yes (true) or No; end A has no stressOutput field and is always true
    std::vector<double> dims;   // dimension1 .. dimension<n> of the section at this station (n depends on the type)
    double nonStructMass = 0.0; // nonstructural mass per unit length at this station
};

// One BeamShapeProp card: a beam property given by the dimensions of its cross-section, possibly different at several
// stations along the element.
//
// Record:
//   BeamShapeProp;id;matId;sectionGroup;kind;dimension1;nonStructMass;<stations: stressOutput;stationRatio;
//     stationDimension1;stationNonStructMass>
//   BeamShapeProp;id;matId;sectionGroup;kind;dimension1;dimension2;nonStructMass;<stations: stressOutput;
//     stationRatio;stationDimension1;stationDimension2;stationNonStructMass>
//   BeamShapeProp;id;matId;sectionGroup;kind;dimension1;dimension2;dimension3;nonStructMass;<stations: stressOutput;
//     stationRatio;stationDimension1;stationDimension2;stationDimension3;stationNonStructMass>
//   BeamShapeProp;id;matId;sectionGroup;kind;dimension1;dimension2;dimension3;dimension4;dimension5;nonStructMass;
//     <stations: stressOutput;stationRatio;stationDimension1;stationDimension2;stationDimension3;stationDimension4;
//     stationDimension5;stationNonStructMass>
//   BeamShapeProp;id;matId;sectionGroup;kind;dimension1;dimension2;dimension3;dimension4;dimension5;dimension6;
//     nonStructMass;<stations: stressOutput;stationRatio;stationDimension1;stationDimension2;stationDimension3;
//     stationDimension4;stationDimension5;stationDimension6;stationNonStructMass>
//   BeamShapeProp;id;matId;sectionGroup;kind;dimension1;dimension2;dimension3;dimension4;dimension5;dimension6;
//     dimension7;dimension8;dimension9;dimension10;nonStructMass;<stations: stressOutput;stationRatio;
//     stationDimension1;stationDimension2;stationDimension3;stationDimension4;stationDimension5;stationDimension6;
//     stationDimension7;stationDimension8;stationDimension9;stationDimension10;stationNonStructMass>
//   BeamShapeProp;id;matId;sectionGroup;kind;dimension1;dimension2;dimension3;dimension4;nonStructMass;
//     <stations: stressOutput;stationRatio;stationDimension1;stationDimension2;stationDimension3;stationDimension4;
//     stationNonStructMass>
//
// Only the standard section library (sections::STANDARD_SECTION_LIBRARY, the default) is known: `type` is one of its
// sections (sections::standardSections) and every station has the number of dimensions of that section. `stations`
// holds every station in the order of the card, end A first (stationRatio 0.0). Blank values are stored resolved: at
// the station X/XB = 1.0 a blank dimension or NonStructMass is the value at end A, at an intermediate station it is the
// linear interpolation between the two ends. A card with only end A is a uniform beam. A DoubleBoxSection section with
// dimension5 to dimension10 blank gets the defaults of a BarShapeProp DoubleBoxSection (dimension5 to dimension8 equal
// to dimension4, dimension9 and dimension10 to dimension6).
struct BeamShapePropCard
{
    // The total number of dimensions at all stations must be less than 200.
    static constexpr std::size_t MAX_TOTAL_DIMENSIONS = 199;

    base::EntityId id = 0;
    base::EntityId matId = 0;
    std::string kind; // "Rod", "Tube", "ISection", "Box", ...
    std::vector<BeamShapePropStation> stations{BeamShapePropStation{}};
};

} // namespace oor::model
