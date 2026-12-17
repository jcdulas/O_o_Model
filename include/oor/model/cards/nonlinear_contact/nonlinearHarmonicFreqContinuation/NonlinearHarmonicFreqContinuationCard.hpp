#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <optional>
#include <string>

namespace oor::model
{

// One NonlinearHarmonicFreqContinuation card: the forcing frequencies of a nonlinear harmonic response by the improved
// continuation procedure (SOL 128, CONTP = 2 of NonlinearHarmonicSolverParams).
//
// Record: NonlinearHarmonicFreqContinuation;id;initialFreq;initialStep;minimumStepSize;maximumStepSize;maximumSteps;
//     minimumFreq;maximumFreq;derivativeStep;printOnFailure;outputRequest;outputFreqStep;outputFreqTolerance;
//     outputStartFreq;outputEndFreq
// The third line is the user output request: it is there only with the keyword outputRequest, which then needs
// outputFreqStep.
struct NonlinearHarmonicFreqContinuationCard
{
    base::EntityId id = 0;                 // the NonlinearHarmonicFreqList field of a NonlinearHarmonicParams names it
    double initialFreq = 0.0;              // initialFreq: the frequency the continuation starts at (not negative)
    double initialStep = 0.0;              // initialStep: the first step, up or down (not zero)
    std::optional<double> minimumStepSize; // minimumStepSize: blank is 1.0E-5 * |initialStep|
    std::optional<double> maximumStepSize; // maximumStepSize: blank is 100 * |initialStep|
    std::int32_t maximumSteps = 3;         // maximumSteps: the most steps before the procedure stops
    double minimumFreq = 0.0;              // minimumFreq: the frequency that stops it going down
    std::optional<double> maximumFreq;     // maximumFreq: blank is initialFreq + |initialStep| * maximumSteps
    double derivativeStep = 1.0E-3;    // derivativeStep: the central difference step of the derivatives of the loads
    std::string printOnFailure = "No"; // printOnFailure: Yes prints output when the convergence fails
    bool outputRequest = false;            // the output request line is there
    double outputFreqStep = 0.0;           // outputFreqStep: the frequency step of the output
    double outputFreqTolerance =
        5.0; // outputFreqTolerance: the tolerance in percent of outputFreqStep for the closest step
    std::optional<double> outputStartFreq; // outputStartFreq: blank is initialFreq
    std::optional<double> outputEndFreq;   // outputEndFreq: blank is maximumFreq
};

} // namespace oor::model
