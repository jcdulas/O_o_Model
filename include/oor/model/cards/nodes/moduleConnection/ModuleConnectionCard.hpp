#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nodes/ModuleIds.hpp"

#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

namespace oor::model
{

// How the boundary points that a ModuleConnection finds are connected (the kind field). The enumerators are numbered in
// the order of MODULE_CONNECTION_TYPE_WORDS.
enum class ModuleConnectionType : std::uint8_t
{
    Merge, // Merge: the points are moved to the location and tied by a RigidBodyStar
    Rigid, // Rigid: the points stay where they are and are tied by RigidBodyStar elements
    Rrbe2, // RigidStarReleased: they stay, and only the independent points of the RigidBodyStar elements of the model
           // are used
    // ModuleRigidStar (the default): they are moved, and only the independent points of the RigidBodyStar elements are
    // used
    Mrbe2
};

inline constexpr std::array<std::string_view, 4> MODULE_CONNECTION_TYPE_WORDS{"Merge", "Rigid", "RigidStarReleased",
                                                                              "ModuleRigidStar"};

// One ModuleConnection card: how the boundary points of the modules are connected at a location (SOLs 101, 103 to 112).
//
// Record: ModuleConnection;id;kind;tolerance;xCoord;locationNode;yCoord;zCoord;moduleId;frameId;
//     <points: memberModuleId;memberNodeId>
// The search location is either the point xCoord, yCoord, zCoord in the coordinate system frameId of module 0 (fields 4
// to 6 and 8) or the grid point locationNode of module moduleId (fields 4 and 7): the card has both layouts, told by
// field 4, which is an integer above zero for a locationNode and a real for xCoord (any other number, including an
// integer, is read as xCoord, as for the Bushing). A card with a grid point has no xCoord, yCoord, zCoord or frameId,
// and a moduleId needs a grid point; the card keeps `grid` 0 for the first layout. When locationNode is used it is the
// independent point of the RigidBodyStar.
//
// The (memberModuleId<i>, memberNodeId<i>) pairs say which points of which module are tested against the location
// within tolerance: memberNodeId<i> blank or zero is every grid point of the module, so a pair keeps memberNodeId 0 and
// is written with its memberModuleId, which a pair of module 0 with no memberNodeId needs to be there at all (a pair of
// two blanks is padding). The continuation lines are optional (not needed in the automatic search). memberModuleId<i>
// may repeat. Scalar points go in memberNodeId<i> with locationNode, xCoord, yCoord, zCoord, moduleId and frameId left
// blank ("should", not checked).
//
// id numbers the boundary and no two ModuleConnection cards have the same one. tolerance 0.0 is the default: the
// tolerance of the ModuleBulkOptions of the module, then the value of the Parameter ConnectionTolerance. The module
// numbers are plain integers; the points of module 0 are looked up in this model (a grid or scalar point), the points
// of the other modules are not, and frameId names a coordinate system of module 0. The card belongs in the main Bulk
// Data and is meaningful only when the deck has modules; the reader keeps it wherever it stands.
struct ModuleConnectionCard
{
    base::EntityId id = 0;
    ModuleConnectionType type = ModuleConnectionType::Mrbe2;
    double tolerance = 0.0; // 0.0: the tolerance of the ModuleBulkOptions, else Parameter ConnectionTolerance

    // The location as a point: xCoord, yCoord, zCoord in the system frameId of module 0 (0 is the basic system).
    double xCoord = 0.0;
    double yCoord = 0.0;
    double zCoord = 0.0;
    base::EntityId frameId = 0;

    // The location as a grid point of a module: 0 when the location is the point xCoord, yCoord, zCoord.
    base::EntityId locationNode = 0;
    base::EntityId moduleId = 0; // the module that holds it; 0 is the main Bulk Data

    std::vector<ModuleId>
        points; // (memberModuleId<i>, memberNodeId<i>): memberNodeId<i> 0 is every grid point of the module

    [[nodiscard]] bool usesGrid() const noexcept { return locationNode != 0; }
    [[nodiscard]] bool operator==(const ModuleConnectionCard&) const noexcept = default;
};

} // namespace oor::model
