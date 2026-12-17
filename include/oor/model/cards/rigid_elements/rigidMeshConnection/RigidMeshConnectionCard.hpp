#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

enum class RigidMeshConnectionSecondary : std::uint8_t
{
    Surface, // Surface (the default): the faces of a ContactElemSurface, which secondaryId names
    Grid     // Node: grid points listed by an IdList or a ContactNodeRegion, which secondaryId names
};

inline constexpr std::array<std::string_view, 2> RIGID_MESH_CONNECTION_SECONDARY_WORDS{"Surface", "Node"};

// primaryType of a RigidMeshConnection: what the primary side is made of. The format lists one kind only, the faces of
// a ContactElemSurface; the enumeration has the one enumerator so that a second kind is one more word.
enum class RigidMeshConnectionPrimary : std::uint8_t
{
    Surface // Surface (the default): the faces of the ContactElemSurface that primaryId names
};

inline constexpr std::array<std::string_view, 1> RIGID_MESH_CONNECTION_PRIMARY_WORDS{"Surface"};

// option of a RigidMeshConnection: how grid points are tied when the secondary side is a list of grid points
// (secondaryType = Node).
enum class RigidMeshConnectionOption : std::uint8_t
{
    Normal, // Normal (the default): the points are tied to the primary surface
    Shell   // Shell: the points are on the edge of shell or beam elements, which are tied to a shell surface
};

inline constexpr std::array<std::string_view, 2> RIGID_MESH_CONNECTION_OPTION_WORDS{"Normal", "Shell"};

// closeGaps of a RigidMeshConnection: whether the gaps between the two sides are closed.
enum class RigidMeshConnectionGapClosing : std::uint8_t
{
    No, // No (the default)
    Yes // Yes: the secondary side is moved onto the primary one
};

inline constexpr std::array<std::string_view, 2> RIGID_MESH_CONNECTION_GAP_CLOSING_WORDS{"No", "Yes"};

// gapMeasure of a RigidMeshConnection: what gapValue means.
enum class RigidMeshConnectionGapMeasure : std::uint8_t
{
    Distance // Distance (the default): gapValue is a length
};

inline constexpr std::array<std::string_view, 1> RIGID_MESH_CONNECTION_GAP_MEASURE_WORDS{"Distance"};

// One RigidMeshConnection card (SOL 700): a rigid connection that ties two parts of Lagrangian meshes together (two
// surfaces, grid points to a surface, or the edge of shells to a shell surface).
//
// Record: RigidMeshConnection;id;secondaryType;primaryType;secondaryId;primaryId;option;closeGaps;gapMeasure;gapValue
// The format draws a blank line between the two that have fields, so closeGaps, gapMeasure and gapValue are fields 17
// to 19 of the card, and fields 7 to 16 are blank: a deck that puts closeGaps in field 9 is refused. A card whose last
// three fields are all the default is written on its first line alone.
//
// id is the number of the connection, unique among the RigidMeshConnection cards (a category of its own, no other card
// names it). The defaults are all static, so the card stores the words and the number as the format gives them:
// Surface, Surface, Normal, No, Distance and 1.0E20. secondaryId is the ID of a ContactElemSurface when secondaryType
// is Surface, and of an IdList or a ContactNodeRegion when it is Node (the card cannot tell which of the last two it
// is, so that ID is not a reference); primaryId is always the ID of a ContactElemSurface. option only counts for
// secondaryType = Node and the card keeps it whatever secondaryType is.
struct RigidMeshConnectionCard
{
    static constexpr double DEFAULT_GAP_VALUE = 1.0E20;

    base::EntityId id = 0;
    RigidMeshConnectionSecondary secondaryType = RigidMeshConnectionSecondary::Surface;
    RigidMeshConnectionPrimary primaryType = RigidMeshConnectionPrimary::Surface;
    base::EntityId secondaryId = 0;
    base::EntityId primaryId = 0;
    RigidMeshConnectionOption option = RigidMeshConnectionOption::Normal;
    RigidMeshConnectionGapClosing closeGaps = RigidMeshConnectionGapClosing::No;
    RigidMeshConnectionGapMeasure gapMeasure = RigidMeshConnectionGapMeasure::Distance;
    double gapValue = DEFAULT_GAP_VALUE;
};

} // namespace oor::model
