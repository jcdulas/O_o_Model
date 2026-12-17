#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

// One failure criterion of a FailureMat card (a "criteria" block). The meaning of the values depends on the criterion,
// see the FailureMat card: for the maximum stress criterion (1) criterionValue1 to criterionValue9 are the stress
// limits, for the maximum strain criterion (2) strainLimit1 to strainLimit9 are the strain limits, for the Hill,
// Hoffman and Tsai-Wu criteria (3, 4, 5) criterionValue1 to criterionValue9 are stress limits and criterionValue10 to
// criterionValue12 the interactive strength constants of the last one, and so on. A blank value is kept absent.
struct FailureMatCriterion
{
    static constexpr std::size_t CRITERION_VALUES = 12;
    static constexpr std::size_t STRAIN_LIMIT_VALUES = 9;

    int criterion = 0; // 1 maximum stress, 2 maximum strain, 3 Hill, 4 Hoffman, 5 Tsai-Wu, 7 Hashin, 8 Puck, 10
                       // Hashin-Tape, 11 Hashin-Fabric, 13 user defined (UFAIL); SOL 700: 101 maximum equivalent
                       // stress, 102 Johnson-Cook, 103 maximum plastic strain, 104 maximum pressure, 105 CAP
    std::array<std::optional<double>, CRITERION_VALUES> values{};
    std::optional<double> failureIndexScale; // the failure index scale factor (criteria 3, 4 and 5; 1.0 when blank)
    std::array<std::optional<double>, STRAIN_LIMIT_VALUES> strainValues{};
    // The character fields of a SOL 700 criterion, in the order of the format: method of 102 (Continue or Discard),
    // TYPE (SoilModel or RockModel) and IterativeSolverOptions (VectorizedIterations or FullIterations) of 105; empty
    // when blank and for the other criteria.
    std::array<std::string, 2> words{};
};

// One FailureMat card: the failure model of the linear elastic material with the same ID (SOL 400 and the linear
// solution sequences with layered solids). Up to three criteria may be given; for the progressive failure
// (degradationKind 2 and 3) only the first one counts, the other two give failure indices.
//
// Record: FailureMat;id;degradationKind;<keyed sections>
//   Criterion;criterion;criterionValue1;criterionValue2;criterionValue3;criterionValue4;criterionValue5;
//     criterionValue6;criterionValue7;criterionValue8;criterionValue9;failureIndexScale;criterionValue10;
//     criterionValue11;criterionValue12;strainLimit1;strainLimit2;strainLimit3;strainLimit4;strainLimit5;
//     strainLimit6;strainLimit7;strainLimit8;strainLimit9
//   ProgressiveFailure;residualStiffness;degradationParameter2;degradationParameter3;degradationParameter4;
//     degradationParameter5
// degradationKind is 0 (the default: failure indices only), 2 (gradual selective stiffness degradation) or 3 (immediate
// degradation). The format also names an alternate format with a packed criteria67 word, which it does not draw; it is
// not read. residualStiffness is the residual stiffness fraction (0.01 when blank); degradationParameter2 to
// degradationParameter5 are used by the Hashin, Puck and Hashin-Tape criteria only (0.0 when blank). id is the ID of
// the IsoMat, AnisoMat2D, OrthoMat2D, OrthoMat3DNonlinear or AnisoMat3D that the card extends.
//
// The SOL 700 form (the SOL 700 form of FailureMat in the format) has the same lines: id on the first line,
// degradationKind blank, one criterion from 101 to 105, no ProgressiveFailure line. Its values sit in the cells of the
// criterionValue and strainLimit values of the same positions, which the reader fills in order: for 101
// maxEquivalentStress and the time step limit (criterionValue1, criterionValue2); for 102 capHardeningExponent1 to
// capHardeningExponent5 and the reference strain rate (criterionValue1 to criterionValue6), roomTemperature
// (criterionValue9), meltTemperature (failureIndexScale), the specific heat (criterionValue10) and the word method (the
// cell of criterionValue11); for 103 the maximum plastic strains in tension and compression, the volume fraction and
// the time step limit (criterionValue1 to criterionValue4); for 104 maxPressure (criterionValue1); for 105 capAlpha,
// capTheta, capGamma, capBeta, capShapeRatio and capHardeningExponent (criterionValue1 to criterionValue6), strainLimit
// (criterionValue9), the initial cap position (failureIndexScale), the two cap constants (criterionValue10,
// criterionValue11), the words of the material type and of the hardening (the cells of criterionValue12 and
// strainLimit1) and the tension cutoff (strainLimit4). The second line of 102 and 105 starts in its third cell.
struct FailureMatCard
{
    static constexpr std::size_t MAX_CRITERIA = 3;
    static constexpr std::size_t PROGRESSIVE_FAILURE_VALUES = 5;

    base::EntityId id = 0; // the material that the card extends
    int degradationKind = 0;
    std::vector<FailureMatCriterion> criteria;
    std::optional<std::array<std::optional<double>, PROGRESSIVE_FAILURE_VALUES>> progressiveFailure;
};

} // namespace oor::model
