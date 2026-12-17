#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// The surface finish of the material of an element (the surfaceFinish field of a FatigueProp), in the order of the
//  format list.
enum class FatiguePropFinish : std::uint8_t
{
    None,
    Polish,
    Ground,
    Machine,
    Poor,
    Rolled,
    Cast,
    Krough, // the roughness factor is finishFactor
    Ksurfc  // the surface roughness in microns is finishFactor
};
inline constexpr std::array<std::string_view, 9> FATIGUE_PROP_FINISH_WORDS{
    "None", "PolishedSurface", "GroundSurface",      "MachinedSurface", "PoorSurface", "RolledSurface",
    "Cast", "RoughnessFactor", "SurfaceFinishFactor"};

// One FatigueProp card: the fatigue properties of the elements that a FatigueDefinition gives it to (its fatiguePropIds
// or fatiguePropIds<i>).
//
// Record: FatigueProp;id;surfaceFinish;finishFactor;fatigueNotchFactor;scaleFactor;offset;treatmentFactor;diameter;
//     thickness1;thickness2;spotWeldFlag
// Field 2 and the first field of the continuation line are unused blank cells (scaleFactor is field 6), so a value
// there is refused.
//
// The defaults are static (surfaceFinish None, fatigueNotchFactor 1.0, scaleFactor 1.0, offset 0.0, treatmentFactor
// 1.0, spotWeldFlag 0) and stored resolved; the writer leaves them blank. finishFactor has no default and is needed
// when surfaceFinish is RoughnessFactor (a factor between 0 and 1) or SurfaceFinishFactor (a roughness, not negative:
// the format asks for a positive value but allows 0.0 for some materials). diameter, thickness1 and thickness2 are for
// spot welds only; thickness1 and thickness2 come as a pair (one given without the other is an error), and the
// thicknesses come from the shells when they are blank.
//
// The ID is unique among the FatigueProp cards (IdSpace::PerCardType, the category FatigueProperty that a
// FatigueDefinition names).
struct FatiguePropCard
{
    base::EntityId id = 0;
    FatiguePropFinish surfaceFinish = FatiguePropFinish::None;
    std::optional<double> finishFactor;
    double fatigueNotchFactor = 1.0;
    double scaleFactor = 1.0;
    double offset = 0.0;
    double treatmentFactor = 1.0;
    std::optional<double> diameter;
    std::optional<double> thickness1;
    std::optional<double> thickness2;
    int spotWeldFlag = 0; // 1: the spot weld diameter is looked up in a table even for a Weld
};

} // namespace oor::model
