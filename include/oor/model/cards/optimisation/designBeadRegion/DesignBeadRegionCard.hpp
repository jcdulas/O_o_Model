#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace oor::model
{

// bufferZone of a DesignBeadRegion: whether a buffer zone separates the beads of the design region from the elements
// outside it.
enum class BeadBuffer : std::uint8_t
{
    Yes, // Yes: the default
    No   // No
};

inline constexpr std::array<std::string_view, 2> BEAD_BUFFER_WORDS{"Yes", "No"};

// skippedNodes of a DesignBeadRegion: which nodes of the elements of the property are left out of the design region.
enum class BeadSkip : std::uint8_t
{
    Bc, // BoundaryCondition: the nodes of SinglePointConstr and SinglePointConstrList
    // LoadCombination: the nodes of PointForceLoad, PointForceLoadAlongLine, PointForceLoadNormal, PointMomentLoad,
    // PointMomentLoadAlongLine, PointMomentLoadNormal and EnforcedMotionConstr
    Load,
    Both, // Both: either of them (the default)
    None  // None: none: every node of the elements of the property is in the region
};

inline constexpr std::array<std::string_view, 4> BEAD_SKIP_WORDS{"BoundaryCondition", "Load", "Both", "None"};

inline constexpr std::array<std::string_view, 4> DESIGN_BEAD_REGION_PROPERTY_TYPES{"ShellProp", "ShearPanelProp",
                                                                                   "CompProp", "CompPropGlobal"};

// The DesignVar line of a DesignBeadRegion: how the bead design variables, which the solver generates, move the grid
// points.
struct BeadDesignLine
{
    static constexpr double DEFAULT_LOWER_BOUND = 0.0;
    static constexpr double DEFAULT_UPPER_BOUND = 1.0;
    static constexpr double DEFAULT_MOVE_LIMIT = 0.2;

    // The draw direction (directionX, directionY, directionZ) in the system frameId; empty is ElementNormals, the
    // normals of the elements (what a blank field means too).
    std::optional<std::array<double, 3>> direction;
    base::EntityId frameId = 0; // the coordinate system of the direction; 0 is the basic system
    double lowerBound = DEFAULT_LOWER_BOUND;
    double upperBound = DEFAULT_UPPER_BOUND;
    double designVarMoveLimit = DEFAULT_MOVE_LIMIT;

    [[nodiscard]] bool operator==(const BeadDesignLine&) const noexcept = default;
};

// The Node line of a DesignBeadRegion: the IdList of the grid points that are taken out of the design regions
// (excludedNodeSetId) and the IdList of those that are added to them (addedNodeSetId); either is 0 when blank.
struct BeadGridLine
{
    base::EntityId excludedNodeSetId = 0;
    base::EntityId addedNodeSetId = 0;

    [[nodiscard]] bool operator==(const BeadGridLine&) const noexcept = default;
};

// One DesignBeadRegion card: a design region of a topography (bead or stamp) optimisation: the nodes of the elements of
// one property, which the beads of the given size move.
//
// Record: DesignBeadRegion;id;propType;propId;minWidth;maxHeight;angle;bufferZone;skippedNodes;<keyed sections>
//   DesignVar;directionX;directionY;directionZ;frameId;lowerBound;upperBound;designVarMoveLimit
//   Nodes;excludedNodeSetId;addedNodeSetId
// propType is ShellProp, ShearPanelProp, CompProp or CompPropGlobal (the format lists these four) and propId the
// property. minWidth, the minimum width of a bead, and maxHeight, the maximum height (the height when upperBound is 1),
// are positive; angle, the draw angle in degrees, is between 0 and 90. bufferZone is Yes when blank, skippedNodes is
// Both when blank: defaults that do not depend on another field, stored as they are and written as blanks. A DesignVar
// line with the direction left blank or ElementNormals moves the grids along the normals of the elements, and with
// directionX, directionY and directionZ (all three) along that vector; lowerBound is 0 and upperBound 1 when blank
// (lowerBound below upperBound, and 1 for upperBound sets the height of the beads at maxHeight), designVarMoveLimit
// 0.2, and frameId the basic system. The lines are read in either order and written in the order DesignVar, Node. The
// ID is unique among the DesignBeadRegion cards (several of them may be in a model).
struct DesignBeadRegionCard
{
    base::EntityId id = 0;
    std::string propType; // the neutral name of the property card ("ShellProp")
    base::EntityId propId = 0;
    double minWidth = 0.0;
    double maxHeight = 0.0;
    double angle = 0.0;
    BeadBuffer bufferZone = BeadBuffer::Yes;
    BeadSkip skippedNodes = BeadSkip::Both;
    std::optional<BeadDesignLine> design;
    std::optional<BeadGridLine> grids;

    [[nodiscard]] bool operator==(const DesignBeadRegionCard&) const noexcept = default;
};

} // namespace oor::model
