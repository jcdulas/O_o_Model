#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace oor::model
{

// The enumerators of this file are numbered in the order of the array of words that follows each, so the position of a
// word is the value of its enumerator (`keywordText` and `parseKeyword` of explicit/ExplicitSupport.hpp).

// When a transverse shear failure fails the element (transverseShear).
enum class UserCompositeFailureMatShearFailure : std::uint8_t
{
    Sublayer, // SublaminateShear (the default): when the sublayer fails
    Element   // Elements: when the element fails
};

inline constexpr std::array<std::string_view, 2> USER_COMPOSITE_FAILURE_SHEAR_FAILURE_WORDS{"SublaminateShear",
                                                                                            "Elements"};

// How the stresses degrade after a failure (degradation).
enum class UserCompositeFailureMatDegradation : std::uint8_t
{
    Steps,   // Steps (the default): by time steps
    Time,    // Time: by time
    Velocity // Velocity: by velocity
};

inline constexpr std::array<std::string_view, 3> USER_COMPOSITE_FAILURE_DEGRADATION_WORDS{"Steps", "Time", "Velocity"};

// When the degradation starts (degradationStart).
enum class UserCompositeFailureMatDegradationStart : std::uint8_t
{
    Individual, // IndividualDegradation (the default): per distinct failure mode
    All         // All: when all the elastic constants are zero
};

inline constexpr std::array<std::string_view, 2> USER_COMPOSITE_FAILURE_DEGRADATION_START_WORDS{"IndividualDegradation",
                                                                                                "All"};

// One UserCompositeFailureMat card (SOL 700 only): an orthotropic material of shell composites with its failure model
// and property degradation, whose failure is computed by a user subroutine. The file management statement
// ServiceConnection names the group of the subroutines: it is a File Management statement and not part of the card.
//
// Record: UserCompositeFailureMat;id;groupName;userRoutineName;youngsModulus1;youngsModulus2;poissonRatio12;
//     shearModulus12;shearModulus1Z;shearModulus2Z;density;historyVariableCount;shearStrength;
//     nonlinearShearCoefficient;transverseShear;interactionTerm12;tensionStrength1;compressionStrength1;
//     tensionStrength2;compressionStrength2;degradation;degradationParameter;degradationStart;fiberTensionTheory;
//     fiberCompressionTheory;matrixTensionTheory;matrixCompressionTheory;matrixShearTheory;fiberTensionDegradation;
//     fiberCompressionDegradation;matrixTensionDegradation;matrixCompressionDegradation;matrixShearDegradation
// The four failure stresses are tensionStrength1, compressionStrength1, tensionStrength2 and compressionStrength2 (the
// layout of the format misprints compressionStrength1 as tensionStrength1). id, youngsModulus1, youngsModulus2,
// poissonRatio12, shearModulus12 and density are required, and so are the four failure stresses tensionStrength1,
// compressionStrength1, tensionStrength2 and compressionStrength2 (all greater than zero). shearModulus1Z and
// shearModulus2Z (the transverse shear moduli) are shearModulus12 when blank: the format says so for shearModulus1Z and
// gives no description of shearModulus2Z, which follows the OrthoMat2D (the fields are those of the OrthoMat2D and
// OrthoMat2DFailure); both are stored resolved. groupName is required and userRoutineName blank when not given (the
// default routine is EXCOMP), each a name of at most eight characters. historyVariableCount, the number of additional
// history variables, is 0 to 9 (0 by default). degradationParameter (100.0) is a real here as in the OrthoMat2DFailure:
// a number of steps, a time interval or a velocity according to degradation, greater than zero as the OrthoMat2DFailure
// says. fiberTensionTheory to matrixShearTheory name the failure modes: the format gives no list of words for the user
// model, so each is a word of at most eight characters, or blank. The five degradation words are four characters of 0
// and 1 each (1 denotes property degradation), kept as text so that the leading zeros stay: 1111, 1010, 0110, 0110 and
// 0001 when blank.
struct UserCompositeFailureMatCard
{
    static constexpr std::int32_t MAX_HISTORY_VARIABLES = 9;
    static constexpr double DEFAULT_VALUE = 100.0;

    base::EntityId id = 0;
    std::string groupName;
    std::string userRoutineName; // empty when blank
    double youngsModulus1 = 0.0;
    double youngsModulus2 = 0.0;
    double poissonRatio12 = 0.0;
    double shearModulus12 = 0.0;
    double shearModulus1Z = 0.0; // stored resolved: a blank shearModulus1Z is shearModulus12
    double shearModulus2Z = 0.0; // stored resolved: a blank shearModulus2Z is shearModulus12
    double density = 0.0;
    std::int32_t historyVariableCount = 0;
    double shearStrength = 0.0;
    double nonlinearShearCoefficient = 0.0;
    UserCompositeFailureMatShearFailure transverseShear = UserCompositeFailureMatShearFailure::Sublayer;
    double interactionTerm12 = 0.0;
    double tensionStrength1 = 0.0;
    double compressionStrength1 = 0.0;
    double tensionStrength2 = 0.0;
    double compressionStrength2 = 0.0;
    UserCompositeFailureMatDegradation degradation = UserCompositeFailureMatDegradation::Steps;
    double degradationParameter = DEFAULT_VALUE;
    UserCompositeFailureMatDegradationStart degradationStart = UserCompositeFailureMatDegradationStart::Individual;
    std::string fiberTensionTheory; // the five failure modes; empty when blank
    std::string fiberCompressionTheory;
    std::string matrixTensionTheory;
    std::string matrixCompressionTheory;
    std::string matrixShearTheory;
    std::string fiberTensionDegradation = "1111";
    std::string fiberCompressionDegradation = "1010";
    std::string matrixTensionDegradation = "0110";
    std::string matrixCompressionDegradation = "0110";
    std::string matrixShearDegradation = "0001";
};

} // namespace oor::model
