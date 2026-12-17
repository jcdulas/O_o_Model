#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// The default of volumeCutoffTolerance, the volume cutoff tolerance.
inline constexpr double CONSTANT_SPALLATION_DEFAULT_CUTOFF_TOLERANCE = 1.0E-4;

// One ConstantSpallation card (SOL 700): the constant spallation model, in which the minimum pressure is constant. An
// element whose pressure falls below the minimum pressure spalls: its pressure and its yield stress are set to zero and
// a void is created. An EulerMat names the model in its id field.
//
// Record: ConstantSpallation;id;minPressure;volumeCutoffTolerance;maxVoidFraction
// id is the number of the spall model: the first field of the card, not a property (the category is SpallModel and the
// ID is unique among the ConstantSpallation cards). minPressure is the minimum pressure, not positive (0.0). A void
// fraction smaller than volumeCutoffTolerance (greater than zero, 1.E-4; Eulerian elements only) is set to zero, to
// keep the void fractions from being too small. maxVoidFraction (not negative, 0.0) is the largest void fraction an
// element may have and still carry a tensile stress; with zero any void fraction means failure. The format advises a
// maxVoidFraction larger than volumeCutoffTolerance, a rule of good practice that the card does not check. minPressure
// is meant to be negative, yet its default is zero: the card accepts zero, the default.
struct ConstantSpallationCard
{
    base::EntityId id = 0;    // unique among the spall models
    double minPressure = 0.0; // minimum pressure, not positive
    double volumeCutoffTolerance =
        CONSTANT_SPALLATION_DEFAULT_CUTOFF_TOLERANCE; // volume cutoff tolerance, greater than zero
    double maxVoidFraction = 0.0;                     // largest void fraction under tension, not negative
};

} // namespace oor::model
