#pragma once

#include <string>

namespace oor::model
{

// One AxisymFluidSymmetry card: the symmetry of the structural boundary of an axisymmetric fluid model.
//
// Record: AxisymFluidSymmetry;sectionCount;planeSymmetry1;planeSymmetry2
// sectionCount is the (even) number of symmetric sections of the structure around the circumference; planeSymmetry1 and
// planeSymmetry2 are the constraints of the structure at the first and second planes of symmetry: Symmetric
// or Antisymmetric.
struct AxisymFluidSymmetryCard
{
    int sectionCount = 2;
    std::string planeSymmetry1 = "Symmetric";
    std::string planeSymmetry2 = "Symmetric";
};

} // namespace oor::model
