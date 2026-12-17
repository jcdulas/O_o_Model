#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string>

namespace oor::model
{

// The failure theory of an OrthoMat2DFailure card (theory), and the theory that defines one failure mode of the
// CombinedFailure theory.
enum class OrthoMat2DFailureTheory : std::uint8_t
{
    None,         // blank: no failure
    Hill,         // Hill: Tsai-Hill
    Tsai,         // TsaiWu: Tsai-Wu
    ModifiedTsai, // ModifiedTsaiWu: modified Tsai-Wu
    MaxStress,    // StressTheory: maximum stress
    Chang,        // ChangChangFailure: Chang-Chang
    Combination,  // CombinedFailure: one theory for each failure mode (not for a mode)
    Hashin        // HashinFailure
};

// transverseShear: when a transverse shear failure fails the element.
enum class OrthoMat2DFailureShearFailure : std::uint8_t
{
    Sublayer, // SublaminateShear (the default): when the sublayer fails
    Element   // Elements: when the element fails
};

// degradation: how the stresses degrade after a failure.
enum class OrthoMat2DFailureDegradation : std::uint8_t
{
    Steps,   // Steps (the default): by time steps
    Time,    // Time: by time
    Velocity // Velocity: by velocity
};

// degradationStart: when the degradation starts.
enum class OrthoMat2DFailureDegradationStart : std::uint8_t
{
    Individual, // IndividualDegradation (the default): per failure mode
    All         // All: when all the elastic constants are zero
};

// One OrthoMat2DFailure card: the failure properties of an orthotropic material for shell elements (SOL 700); the
// OrthoMat2D with the same ID holds the elastic constants.
//
// Record: OrthoMat2DFailure;id;theory;historyVariableCount;shearStrength;nonlinearShearCoefficient;transverseShear;
//     interactionTerm12;tensionStrength1;compressionStrength1;tensionStrength2;compressionStrength2;degradation;
//     degradationParameter;degradationStart;fiberTensionTheory;fiberCompressionTheory;matrixTensionTheory;
//     matrixCompressionTheory;matrixShearTheory;fiberTensionDegradation;fiberCompressionDegradation;
//     matrixTensionDegradation;matrixCompressionDegradation;matrixShearDegradation
// shearStrength, the failure stress of the in-plane shear, is greater than zero. historyVariableCount (0 to 9) is the
// number of additional history variables of a user model, nonlinearShearCoefficient (0.0) the nonlinear shear
// coefficient, interactionTerm12 (0.0) the interaction term of the Tsai-Wu theory. tensionStrength1,
// compressionStrength1, tensionStrength2 and compressionStrength2 (0.0 when blank) are the failure stresses of the
// fibre and matrix directions, greater than zero for a card that selects a theory. degradationParameter (100.0) is the
// number of steps, the time interval or the velocity of degradation. The five failure modes of theory =
// CombinedFailure, in `modes` as (fiberTensionTheory, fiberCompressionTheory, matrixTensionTheory,
// matrixCompressionTheory, matrixShearTheory), each name one of the theories (not CombinedFailure) and are all required
// for that theory. The five degradation words are four characters of 0 and 1 each (1 denotes property degradation),
// kept as text so that the leading zeros stay: `degradation` is (fiberTensionDegradation, fiberCompressionDegradation,
// matrixTensionDegradation, matrixCompressionDegradation, matrixShearDegradation), which are 1111, 1010, 0110, 0110 and
// 0001 when blank.
struct OrthoMat2DFailureCard
{
    static constexpr std::size_t MODES = 5;

    base::EntityId id = 0; // the OrthoMat2D that the card extends
    OrthoMat2DFailureTheory theory = OrthoMat2DFailureTheory::None;
    int historyVariableCount = 0;
    double shearStrength = 0.0;
    double nonlinearShearCoefficient = 0.0;
    OrthoMat2DFailureShearFailure transverseShear = OrthoMat2DFailureShearFailure::Sublayer;
    double interactionTerm12 = 0.0;
    double tensionStrength1 = 0.0;
    double compressionStrength1 = 0.0;
    double tensionStrength2 = 0.0;
    double compressionStrength2 = 0.0;
    OrthoMat2DFailureDegradation degradation = OrthoMat2DFailureDegradation::Steps;
    double degradationParameter = 100.0;
    OrthoMat2DFailureDegradationStart degradationStart = OrthoMat2DFailureDegradationStart::Individual;
    std::array<OrthoMat2DFailureTheory, MODES> modes{};
    std::array<std::string, MODES> propertyDegradation = {"1111", "1010", "0110", "0110", "0001"};
};

} // namespace oor::model
