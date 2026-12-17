#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace oor::model
{

// The Static line: the static strength and the common parameters of the fatigue material.
struct FatigueMatStatic
{
    std::optional<double> yieldStrength;
    std::optional<double> ultimateTensileStrength;
    std::optional<int> materialCode; // the material code of the table (SOLs 101, 103, 112)
    std::string curveKind; // MeanStress, AmplitudeMeanStress, StressRatio, AmplitudeStressRatio, ConstantLife,
                           // AmplitudeConstantLife (SOLs 101, 103, 112) or Amplitude, Range (108, 111); blank
    std::optional<double> testStressRatio;     // the R-ratio of the test that made the S-N curve (-1.0 when blank)
    std::optional<double> standardError;       // the standard error of log(N) (0.1 when blank)
    std::optional<double> plasticPoissonRatio; // the plastic Poisson's ratio (0.5 when blank)
    std::optional<double> areaReduction;       // the percentage reduction in area, on the second line
};

// An S-N curve: the line of a snCurve, spotWeldSheetCurve1, spotWeldSheetCurve2, seamWeldBendingCurve or
// seamWeldMembraneCurve keyword and the three optional lines after it.
struct FatigueMatCurve
{
    // snCurveTerm snCurveTerm2 snCurveTerm3 snCurveTerm4 snCurveTerm5 standardError snCurveTerm7
    std::array<std::optional<double>, 7> curve{};
    // meanStressTerm meanStressTerm2 meanStressTerm3 meanStressTerm4 meanStressTerm5 meanStressTerm6 meanStressTerm7
    // (the lines of the SOLs 101, 103, 112 only)
    std::array<std::optional<double>, 7> meanStress{};
    // spotWeldTerm spotWeldTerm2 spotWeldTerm3 spotWeldTerm4 spotWeldTerm5 spotWeldTerm6, then spotWeldTerm7
    // spotWeldTerm8 spotWeldTerm9 spotWeldTerm10 spotWeldTerm11 spotWeldTerm12 (spot welds)
    std::array<std::optional<double>, 12> spotWeld{};
};

// The StrainLifeMethod line (an epsilon-N curve) and the line after it.
struct FatigueMatStrainLife
{
    // strainLifeTerm strainLifeTerm2 strainLifeTerm3 strainLifeTerm4 N' K' snCurveTerm (SOLs 101, 103, 112) or GAMMA
    // (SOLs 108, 111), the seventh value
    std::array<std::optional<double>, 7> curve{};
    // strainLifeError strainLifeError2 strainLifeError3 strainLifeError4, and tolerance (SOLs 108, 111; the eighth
    // field of the line)
    std::array<std::optional<double>, 5> errors{};
};

// A run of material IDs of the MatIds line: a single ID (first == last) or "first Through last".
struct FatigueMatIdRun
{
    base::EntityId first = 0;
    base::EntityId last = 0;
};

// The MatIds line: the elastic constants and the list of the IsoMat that the FatigueMat serves.
struct FatigueMatMaterials
{
    std::optional<double> youngsModulus;
    std::optional<double> poissonRatio;
    std::vector<FatigueMatIdRun> matIds;
};

// One FatigueMat card: the fatigue properties of an isotropic metal (SOLs 101, 103, 112 in the time domain, SOLs 108
// and 111 in the frequency domain).
//
// Record: FatigueMat;id;stressUnitFactor;debugOutput;<keyed sections>
//   Static;yieldStrength;ultimateTensileStrength;materialCode;curveKind;testStressRatio;standardError;
//     plasticPoissonRatio;areaReduction
//   StressLifeMethod;snCurveTerm1;snCurveTerm2;snCurveTerm3;snCurveTerm4;snCurveTerm5;snCurveTerm6;snCurveTerm7;
//     meanStressTerm1;meanStressTerm2;meanStressTerm3;meanStressTerm4;meanStressTerm5;meanStressTerm6;
//     meanStressTerm7;spotWeldTerm1;spotWeldTerm2;spotWeldTerm3;spotWeldTerm4;spotWeldTerm5;spotWeldTerm6;
//     spotWeldTerm7;spotWeldTerm8;spotWeldTerm9;spotWeldTerm10;spotWeldTerm11;spotWeldTerm12
//   StressLifeSegment1;snCurveTerm1;snCurveTerm2;snCurveTerm3;snCurveTerm4;snCurveTerm5;snCurveTerm6;snCurveTerm7;
//     meanStressTerm1;meanStressTerm2;meanStressTerm3;meanStressTerm4;meanStressTerm5;meanStressTerm6;
//     meanStressTerm7;spotWeldTerm1;spotWeldTerm2;spotWeldTerm3;spotWeldTerm4;spotWeldTerm5;spotWeldTerm6;
//     spotWeldTerm7;spotWeldTerm8;spotWeldTerm9;spotWeldTerm10;spotWeldTerm11;spotWeldTerm12
//   StressLifeSegment2;snCurveTerm1;snCurveTerm2;snCurveTerm3;snCurveTerm4;snCurveTerm5;snCurveTerm6;snCurveTerm7;
//     meanStressTerm1;meanStressTerm2;meanStressTerm3;meanStressTerm4;meanStressTerm5;meanStressTerm6;
//     meanStressTerm7;spotWeldTerm1;spotWeldTerm2;spotWeldTerm3;spotWeldTerm4;spotWeldTerm5;spotWeldTerm6;
//     spotWeldTerm7;spotWeldTerm8;spotWeldTerm9;spotWeldTerm10;spotWeldTerm11;spotWeldTerm12
//   StressLifeBranch1;snCurveTerm1;snCurveTerm2;snCurveTerm3;snCurveTerm4;snCurveTerm5;snCurveTerm6;snCurveTerm7;
//     meanStressTerm1;meanStressTerm2;meanStressTerm3;meanStressTerm4;meanStressTerm5;meanStressTerm6;
//     meanStressTerm7;spotWeldTerm1;spotWeldTerm2;spotWeldTerm3;spotWeldTerm4;spotWeldTerm5;spotWeldTerm6;
//     spotWeldTerm7;spotWeldTerm8;spotWeldTerm9;spotWeldTerm10;spotWeldTerm11;spotWeldTerm12
//   StressLifeBranch0;snCurveTerm1;snCurveTerm2;snCurveTerm3;snCurveTerm4;snCurveTerm5;snCurveTerm6;snCurveTerm7;
//     meanStressTerm1;meanStressTerm2;meanStressTerm3;meanStressTerm4;meanStressTerm5;meanStressTerm6;
//     meanStressTerm7;spotWeldTerm1;spotWeldTerm2;spotWeldTerm3;spotWeldTerm4;spotWeldTerm5;spotWeldTerm6;
//     spotWeldTerm7;spotWeldTerm8;spotWeldTerm9;spotWeldTerm10;spotWeldTerm11;spotWeldTerm12
//   Table;<tables: tableKeyValue;tableId>
//   MetallicHandbookData;handbookCoefficient1;handbookCoefficient2;handbookCoefficient3;handbookCoefficient4
//   StrainLifeMethod;strainLifeTerm1;strainLifeTerm2;strainLifeTerm3;strainLifeTerm4;strainLifeTerm5;strainLifeTerm6;
//     strainLifeTerm7;strainLifeError1;strainLifeError2;strainLifeError3;strainLifeError4;tolerance
//   MatIds;youngsModulus;poissonRatio
//   (blank key);<matIdList: matIds>
// stressUnitFactor is the conversion factor of the stress units (1.0 when blank), debugOutput (0) the debug flag of the
// SOLs 108 and 111. The Static line is required. id is the ID of the IsoMat that the card serves, unless
// there is a MatIds line, in which case id is the ID of the card alone and the matIds<i> name the IsoMat that
// it serves. A blank value is kept
//      absent.
struct FatigueMatCard
{
    static constexpr std::size_t CURVES =
        5; // snCurve, spotWeldSheetCurve1, spotWeldSheetCurve2, seamWeldBendingCurve, seamWeldMembraneCurve

    base::EntityId id = 0;
    double stressUnitFactor = 1.0;
    int debugOutput = 0;
    FatigueMatStatic fixed;
    std::array<std::optional<FatigueMatCurve>, CURVES> curves{};
    std::optional<std::vector<std::pair<double, base::EntityId>>> table; // (tableKeyValue<i>, tableId<i>)
    std::optional<std::array<std::optional<double>, 4>> handbookCoefficients;
    std::optional<FatigueMatStrainLife> strainLife;
    std::optional<FatigueMatMaterials> materials;
};

} // namespace oor::model
