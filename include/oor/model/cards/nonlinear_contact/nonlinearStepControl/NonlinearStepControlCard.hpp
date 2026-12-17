#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactSectionFields.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One NonlinearStepControl card: the control parameters of the load or time stepping of SOL 400 (mechanical, thermal
// and coupled analysis) and of the contact analysis of SOL 101. The Case Control command NonlinearStepControl=ID
// selects it.
//
// Record: NonlinearStepControl;id;totalTime;controlSetting;<keyed sections>
//   General;maxIterations;minIterations;maxBisections;creepOption
//   LoadCaseContinue;incrementCountCoupled;convergenceCoupled;displacementToleranceCoupled;loadToleranceCoupled;
//     energyToleranceCoupled;maxDivergencesCoupled;maxBisectionsCoupled;maxIterationsCoupled;minIterationsCoupled
//   FixedStepping;incrementCount;outputInterval
//   AdaptiveStepping;initialTimeStepFactor;minTimeStepFactor;maxTimeStepFactor;desiredIterations;timeStepScaleFactor;
//     intermediateOutput;maxSubsteps;dampingKind;dampingFactor;criteriaTableId;physicsOption;targetLimit;
//     minStepRatio;maxStepRatio;timeStepAdjustInterval;stepMultiplier;timeStepHoldBounds;displacementConvergence
//   ArcLengthMethod;steppingMethod;initialTimeStepFactorAdapted;minAdaptiveRatio;maxAdaptiveRatio;
//     desiredIterationsAdapted;maxSubstepsAdapted
//   HeatAnalysis;convergenceHeat;displacementToleranceHeat;loadToleranceHeat;energyToleranceHeat;stiffnessMethodHeat;
//     stiffnessStepHeat;maxQuasiNewtonVectorsHeat;maxLineSearchesHeat;lineSearchToleranceHeat
//   MechanicalAnalysis;convergenceCriteria;displacementTolerance;loadTolerance;energyTolerance;stiffnessMethod;
//     stiffnessUpdateStep;massRatioConvergence;maxQuasiNewtonVectors;maxLineSearches;lineSearchTolerance;
//     frictionStress
//   CoupledAnalysis;heatFromPlasticWork;heatFromFriction
// (the values of a keyword are in the fields after it; the second and third lines of AdaptiveStepping, HeatAnalysis and
// MechanicalAnalysis have no keyword). Only one of LoadCaseContinue, FixedStepping, AdaptiveStepping and
// ArcLengthMethod may be given. With none of them the default is FixedStepping with 50 increments. The criterionTableId
// of the AdaptiveStepping line is the number of a StepControlCriteria, the user criteria of the load stepping (a
// `LoadStepControl` reference: `NonlinearStepControlTable::visitReferences`,
// `NonlinearStepControlFormat::criteriaTable`).
struct NonlinearStepControlCard
{
    base::EntityId id = 0;                     // referenced by the NonlinearStepControl command
    double totalTime = 1.0;                    // the total time of the load case
    std::string controlSetting; // QuasiLinear, MildlyNonlinear, SeverelyNonlinear (SOL 400), LoadCasePerformance or
                                // LoadCaseAccumulation (SOL 101); blank
    std::vector<ContactNamedSection> sections; // the keyword lines with their fields
};

} // namespace oor::model
