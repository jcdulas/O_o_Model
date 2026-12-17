#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>

namespace oor::model
{

// The Symmetry line of a DesignTopologyRegion ("Symmetry"): the planes of mirror symmetry (mirrorPlane1 to
// mirrorPlane3: PlaneXy, PlaneYz or PlaneZx) and the axis of cyclic symmetry (cyclicAxis: XDirection, YDirection or
// ZDirection) with its number of segments in 360 degrees (cyclicSegments), in the coordinate system frameId.
struct DesignTopologyRegionSymmetry
{
    base::EntityId frameId = 0;              // blank: 0
    std::array<std::string, 3> mirrorPlanes; // mirrorPlane1, mirrorPlane2, mirrorPlane3; empty when blank
    std::string cyclicAxis;                  // cyclicAxis; empty when blank
    std::int32_t cyclicSegments = 0;         // cyclicSegments; 0 when blank

    [[nodiscard]] bool operator==(const DesignTopologyRegionSymmetry&) const noexcept = default;
};

// The Casting line ("Casting"): the draw direction of the die (castDirection: XDirection, YDirection, ZDirection, or
// with a minus sign the opposite direction), the number of dies (dieCount: 1 when blank, or 2) and whether the mesh is
// aligned with the direction (alignment: Yes, or No when blank).
struct DesignTopologyRegionCasting
{
    base::EntityId frameId = 0;
    std::string direction;        // castDirection
    std::int32_t dies = 1;        // dieCount
    std::string alignment = "No"; // alignment: Yes or No

    [[nodiscard]] bool operator==(const DesignTopologyRegionCasting&) const noexcept = default;
};

// The Extrusion line ("Extrusion"): the direction of the extrusion (extrusionDirection: XDirection, YDirection or
// ZDirection) and the alignment of the mesh.
struct DesignTopologyRegionExtrusion
{
    base::EntityId frameId = 0;
    std::string direction;        // extrusionDirection
    std::string alignment = "No"; // alignment: Yes or No

    [[nodiscard]] bool operator==(const DesignTopologyRegionExtrusion&) const noexcept = default;
};

// The Overhang line ("Overhang"): the printing direction (overhangDirection: XDirection, YDirection, ZDirection or with
// a minus sign the opposite).
struct DesignTopologyRegionOverhang
{
    base::EntityId frameId = 0;
    std::string direction; // overhangDirection

    [[nodiscard]] bool operator==(const DesignTopologyRegionOverhang&) const noexcept = default;
};

// The member size line ("MemberSize"): the smallest and the largest member, either of which may be blank.
struct DesignTopologyRegionMemberSize
{
    std::optional<double> minimum; // minMemberSize, >= 0
    std::optional<double> maximum; // maxMemberSize, > minMemberSize

    [[nodiscard]] bool operator==(const DesignTopologyRegionMemberSize&) const noexcept = default;
};

// One DesignTopologyRegion card: a region of a topology optimisation, the elements of one property whose density the
// optimisation designs.
//
// Record: DesignTopologyRegion;id;entryLabel;propType;initialValue;lowerBound;designVarMoveLimit;penaltyPower;propId;
//     <keyed sections>
//   Symmetry;frameId;mirrorPlane1;mirrorPlane2;mirrorPlane3;cyclicAxis;cyclicSegments
//   Casting;frameId;castDirection;dieCount;alignment
//   Extrusion;frameId;extrusionDirection;alignment
//   Overhang;frameId;overhangDirection
//   MemberSize;minMemberSize;maxMemberSize
//   Stress;stressLimit
// propType is the property card (RodProp, BarProp, ShellProp, SolidProp, ...) and propId the property, which no other
// DesignTopologyRegion, DesignPropRelationLinear or DesignPropRelationEquation may name (topology and sizing variables
// cannot share a property). initialValue, the initial density, is blank when the format's rule gives it (the constraint
// value, 0.9 or 0.6, which depend on the responses of the deck), designVarMoveLimit when the DELX of the
// DesignOptimParams gives it (0.2) and penaltyPower when 3.0 (4.0 with symmetry constraints) is meant: none of them is
// resolved here, since the value depends on other cards.
struct DesignTopologyRegionCard
{
    static constexpr double DEFAULT_LOWER_BOUND = 0.001;

    base::EntityId id = 0; // unique among the DesignTopologyRegion cards
    std::string entryLabel;
    std::string propType; // the neutral name of the property card type ("SolidProp"), or the word in upper case
    std::optional<double> initialValue;
    double lowerBound = DEFAULT_LOWER_BOUND;
    std::optional<double> designVarMoveLimit;
    std::optional<double> penaltyPower;
    base::EntityId propId = 0;
    std::optional<DesignTopologyRegionSymmetry> symmetry;
    std::optional<DesignTopologyRegionCasting> casting;
    std::optional<DesignTopologyRegionExtrusion> extrusion;
    std::optional<DesignTopologyRegionOverhang> overhang;
    std::optional<DesignTopologyRegionMemberSize> memberSize;
    std::optional<double> stressLimit; // stressLimit
};

} // namespace oor::model
