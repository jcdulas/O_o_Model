#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace oor::model
{

// criterion<i> of a StepControlCriteria: the quantity whose increment limits (or aims at) the load step, and the kind
// of entity it is computed for. The enumerators are numbered in the order of LOAD_STEP_CRITERION_WORDS.
enum class LoadStepCriterion : std::uint8_t
{
    Esi,   // StrainIncrement: element strain increment
    Epsi,  // PlasticStrainIncrement: element plastic strain increment
    Ecsi,  // CreepStrainIncrement: element creep strain increment
    Encsi, // NormalizedCreepStrainIncrement: element normalized creep strain increment
    Estri, // StressIncrement: element stress increment
    Esri,  // StrainEnergyIncrement: element strain energy increment
    Gti,   // TemperatureIncrement: grid temperature increment
    Gdi,   // DisplacementIncrement: grid displacement increment
    Gri,   // RotationIncrement: grid rotation increment
    Enstri // NormalizedStressIncrement: element normalized stress increment
};

inline constexpr std::array<std::string_view, 10> LOAD_STEP_CRITERION_WORDS{
    "StrainIncrement",   "PlasticStrainIncrement",   "CreepStrainIncrement", "NormalizedCreepStrainIncrement",
    "StressIncrement",   "StrainEnergyIncrement",    "TemperatureIncrement", "DisplacementIncrement",
    "RotationIncrement", "NormalizedStressIncrement"};

// A criterion has up to four ranges.
inline constexpr std::size_t STEP_CONTROL_MAX_RANGES = 4;

// One range of a criterion: the limit or target value limit<k> and the largest total value rangeEnd<k> of the quantity
// for which it is used. A blank rangeEnd<k> is not stored (a blank, the default, keeps the range always active), and
// the last rangeEnd<k> used should be zero, which makes its limit<k> the value for all larger totals.
struct StepControlCriteriaRange
{
    double limit = 0.0;         // limit<k>
    std::optional<double> upTo; // rangeEnd<k>: the end of the range of applicability, blank when always active

    [[nodiscard]] bool operator==(const StepControlCriteriaRange&) const noexcept = default;
};

// One criterion: its kind, the TypedIdList that limits it to some elements or grid points (0 is All, the default: a
// blank field and the word All are the same) and its one to four ranges.
struct StepControlCriteriaCriterion
{
    LoadStepCriterion kind = LoadStepCriterion::Esi;
    base::EntityId setId = 0; // setId<i>: a TypedIdList, or 0 for every element or grid point
    std::vector<StepControlCriteriaRange> ranges;

    [[nodiscard]] bool operator==(const StepControlCriteriaCriterion&) const noexcept = default;
};

// One StepControlCriteria card (SOL 400): the user criteria of load stepping control, which a NonlinearStepControl
// names in the criterionTableId of its AdaptiveStepping line. Used as limits the criteria reduce the step when one
// would be violated; used as targets they also increase it when the calculated results are below them.
//
// Record: StepControlCriteria;id;<keyed sections>
//   StrainIncrement;setId;limit1;rangeEnd1;limit2;rangeEnd2;limit3;rangeEnd3;limit4;rangeEnd4
//   PlasticStrainIncrement;setId;limit1;rangeEnd1;limit2;rangeEnd2;limit3;rangeEnd3;limit4;rangeEnd4
//   CreepStrainIncrement;setId;limit1;rangeEnd1;limit2;rangeEnd2;limit3;rangeEnd3;limit4;rangeEnd4
//   NormalizedCreepStrainIncrement;setId;limit1;rangeEnd1;limit2;rangeEnd2;limit3;rangeEnd3;limit4;rangeEnd4
//   StressIncrement;setId;limit1;rangeEnd1;limit2;rangeEnd2;limit3;rangeEnd3;limit4;rangeEnd4
//   StrainEnergyIncrement;setId;limit1;rangeEnd1;limit2;rangeEnd2;limit3;rangeEnd3;limit4;rangeEnd4
//   TemperatureIncrement;setId;limit1;rangeEnd1;limit2;rangeEnd2;limit3;rangeEnd3;limit4;rangeEnd4
//   DisplacementIncrement;setId;limit1;rangeEnd1;limit2;rangeEnd2;limit3;rangeEnd3;limit4;rangeEnd4
//   RotationIncrement;setId;limit1;rangeEnd1;limit2;rangeEnd2;limit3;rangeEnd3;limit4;rangeEnd4
//   NormalizedStressIncrement;setId;limit1;rangeEnd1;limit2;rangeEnd2;limit3;rangeEnd3;limit4;rangeEnd4
// A criterion starts at a line whose first field is a criterion word; the line that follows it holds the fourth range
// when it has one, and the criteria are placed one after the other: a criterion with no fourth range may have no second
// line (the next criterion is then on the line after it), which a layout of fixed pairs of lines would not read. So the
// card is cut into criteria at the lines that start with a criterion word (`ContactSections`), and a line without one
// carries the fourth range of the criterion above it. The writer gives a criterion with three ranges or fewer one line
// and a criterion with four two. id is unique among the StepControlCriteria cards.
//
// Choices of the card: the format gives limit1 and the other limit<k> no default and no range (any real), so a limit<k>
// is required for each range and only finite numbers are checked; a range without a limit<k> but with an rangeEnd<k> is
// refused; the ranges are consecutive (a blank pair ends the list); a criterion word that is not on the format is
// refused.
struct StepControlCriteriaCard
{
    base::EntityId id = 0;
    std::vector<StepControlCriteriaCriterion> criteria;

    [[nodiscard]] bool operator==(const StepControlCriteriaCard&) const noexcept = default;
};

} // namespace oor::model
