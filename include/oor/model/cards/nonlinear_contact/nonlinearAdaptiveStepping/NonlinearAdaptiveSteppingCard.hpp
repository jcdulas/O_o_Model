#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactSectionFields.hpp"

#include <vector>

namespace oor::model
{

// One NonlinearAdaptiveStepping card: the extra parameters of the automatic load or time stepping of SOL 400 (obsolete
// in the later versions of the format, where NonlinearStepControl takes its place).
//
// Record: NonlinearAdaptiveStepping;id;<keyed sections>
//   Stepping;minStepRatio;maxStepRatio;minTimeStep;maxTimeStep;maxSubsteps;recycleCount;timeStepScaleFactor;
//     dampingKind;dampingFactor
//   Creep;creepStepCheck;tensionCutoffStrain;tensionCutoffStress;cutoffTime
// (the values of a keyword are in the fields after it; the second line of Stepping has no keyword).
// The ID is the ID of the NonlinearStaticParams (or NonlinearStepControl) the card extends.
struct NonlinearAdaptiveSteppingCard
{
    base::EntityId id = 0;
    std::vector<ContactNamedSection> sections; // the keyword lines with their fields
};

} // namespace oor::model
