#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// The kind of Euler mesh (the meshType field of an EulerMeshGenerator): a mesh that follows a coupling surface by
// adding and removing elements as it moves, or a plain box of elements. The enumerators are numbered in the order of
// EULER_MESH_TYPE_WORDS.
enum class EulerMeshGeneratorType : std::uint8_t
{
    // Adaptive: the mesh adapts itself around a coupling surface (an EulerLagrangeCoupling names the EulerMeshGenerator
    // in its meshId)
    Adapt,
    Box // Box: a rectangular mesh of SolidHexa elements aligned with the basic system (or with frameId)
};
inline constexpr std::array<std::string_view, 2> EULER_MESH_TYPE_WORDS{"Adaptive", "Box"};

// The kind of mesh that is generated (the propKind field): the format lists Euler only, so the enumeration has
// one word.
enum class EulerMeshGeneratorProperty : std::uint8_t
{
    Euler // Euler (the default)
};
inline constexpr std::array<std::string_view, 1> EULER_MESH_PROPERTY_WORDS{"Euler"};

// How the element size of an Adaptive mesh changes during the run (the resize field).
enum class EulerMeshGeneratorResize : std::uint8_t
{
    None,  // None (the default): the sizes stay as they are
    Scale, // Scale: the elements are scaled by a factor that is a function of time (the tables resizeTableIdX,
           // resizeTableIdY, resizeTableIdZ)
    Length // Length: the element lengths are given as a function of time
};
inline constexpr std::array<std::string_view, 3> EULER_MESH_RESIZE_WORDS{"None", "Scale", "Length"};

// Which Euler elements are re-meshed when the size changes (the remeshMethod field).
enum class EulerMeshGeneratorRemesh : std::uint8_t
{
    All,     // All (the default): every existing element, void regions kept
    Material // Material: only the elements that contain material, void regions removed
};
inline constexpr std::array<std::string_view, 2> EULER_MESH_REMESH_WORDS{"All", "Material"};

// Where the grading of a biased mesh starts (the biasStart field): from the centre of the box, or from the
// reference point.
enum class EulerMeshGeneratorBiasStart : std::uint8_t
{
    Center,   // Center
    Reference // Reference
};
inline constexpr std::array<std::string_view, 2> EULER_MESH_BIAS_START_WORDS{"Center", "Reference"};

// The direction in which the cubes of the mesh are first shared among the processors (the partitionDirection field).
enum class EulerMeshGeneratorPartition : std::uint8_t
{
    X,     // XDirection (the default)
    Y,     // YDirection
    Z,     // ZDirection
    User,  // User: the number of cubes in each direction is given by partitionCountX, partitionCountY, partitionCountZ
    Simple // Simple
};
inline constexpr std::array<std::string_view, 5> EULER_MESH_PARTITION_WORDS{"XDirection", "YDirection", "ZDirection",
                                                                            "User", "Simple"};

// The default of xReference, yReference and zReference.
inline constexpr double EULER_MESH_DEFAULT_REFERENCE = -1.0e-6;

// One EulerMeshGenerator card (SOL 700): the generator of an Eulerian mesh, either a box of elements or a mesh that
// adapts around a coupling surface. It generates the grid points and the SolidHexa elements of the Euler domain, with
// the property propId (an EulerProp or an EulerRegionProp). The card shares its name with the Parameter mesh parameter
// of the format chapter on parameters, which is another thing; the EulerMeshGenerator and EulerMeshBias cards are the
// Bulk Data entries of the Euler mesh.
//
// Record: EulerMeshGenerator;id;meshType;elemSizeX;elemSizeY;elemSizeZ;xReference;yReference;zReference;originX;
//     originY;originZ;widthX;widthY;widthZ;elemCountX;elemCountY;elemCountZ;subMeshId;firstNodeId;firstElemId;
//     propKind;propId;resize;resizeTableIdX;resizeTableIdY;resizeTableIdZ;remeshMethod;biasStart;growthX;growthY;
//     growthZ;biasIdX;biasIdY;biasIdZ;boxOriginX;boxOriginY;boxOriginZ;boxWidthX;boxWidthY;boxWidthZ;frameId;
//     elemsPerCube;cubeCountX;cubeCountY;cubeCountZ;partitionDirection;partitionCountX;partitionCountY;
//     partitionCountZ
// A field is blank when the format leaves it out of the picture; the card refuses a value in such a field.
//
// What a blank field means, and how the card stores it:
//   - elemSizeX, elemSizeY, elemSizeZ, widthX, widthY, widthZ, elemCountX, elemCountY, elemCountZ and the auxiliary box
//     boxOriginX to boxWidthZ have no default: blank is None, and
//   the check asks for the combinations of the format (see below). elemSizeX is not computed from widthX / elemCountX:
//     the card keeps what was written.
//   - xReference, yReference and zReference are -1.0e-6 when blank (a static default: the writer leaves the default
//     blank).
//   - originX, originY and originZ default to xReference, yReference and zReference for a Box mesh and are not used by
//     an Adaptive mesh. A default that depends on another field is stored resolved, so the reader gives a Box mesh the
//     reference point where they are blank and always writes them; an Adaptive mesh keeps them as written (None when
//     blank).
//   - resizeTableIdY and resizeTableIdZ default to resizeTableIdX, cubeCountY and cubeCountZ to cubeCountX,
//     partitionCountY and partitionCountZ to partitionCountX: stored resolved when the first one is given, always
//     written (so the check asks for them whenever resizeTableIdX, cubeCountX, partitionCountX is given).
//   - cubeCountX has the default 1 but, when given, takes precedence over elemsPerCube, so a blank cubeCountX is kept
//     blank (the cubes then come from elemsPerCube); partitionCountX likewise (it is required for partitionDirection =
//     User only).
//   - firstNodeId and firstElemId: blank (0) means one more than the largest number in use, which only the model knows.
//   - subMeshId, frameId, the three IBID fields: 0 is blank. elemsPerCube is 1 when blank.
// The rules of the card (every one comes from the format): meshType is required; propId is required; a Box needs
// elemCountX, elemCountY and elemCountZ and either (elemSizeX, elemSizeY, elemSizeZ) or (widthX, widthY, widthZ); an
// Adaptive needs (elemSizeX, elemSizeY, elemSizeZ) or (widthX, widthY, widthZ) with (elemCountX, elemCountY,
// elemCountZ) (there are only these two forms); resize other than None is for Adaptive only and needs resizeTableIdX;
// frameId cannot be used with Adaptive; an EulerMeshBias needs growthX, growthY and growthZ unless the IBID of that
// direction is given (the IBID overrules the grow factor); the auxiliary box is all six values or none;
// partitionDirection = User needs partitionCountX and each cubeCount a multiple of its partitionCount.
struct EulerMeshGeneratorCard
{
    // Fields 1 to 8
    base::EntityId id = 0; // unique among the meshes
    EulerMeshGeneratorType type = EulerMeshGeneratorType::Box;
    std::optional<double> elemSizeX; // element sizes
    std::optional<double> elemSizeY;
    std::optional<double> elemSizeZ;
    double xReference = EULER_MESH_DEFAULT_REFERENCE; // reference point
    double yReference = EULER_MESH_DEFAULT_REFERENCE;
    double zReference = EULER_MESH_DEFAULT_REFERENCE;

    // Fields 9 to 16
    std::optional<double> originX; // origin of a Box mesh, resolved from the reference point
    std::optional<double> originY;
    std::optional<double> originZ;
    std::optional<double> widthX; // widths of the mesh
    std::optional<double> widthY;
    std::optional<double> widthZ;

    // Fields 17 to 24
    std::optional<std::int32_t> elemCountX; // numbers of elements
    std::optional<std::int32_t> elemCountY;
    std::optional<std::int32_t> elemCountZ;
    base::EntityId subMeshId = 0;   // a finer EulerMeshGenerator that replaces a part of this one, 0 for none
    base::EntityId firstNodeId = 0; // first grid point number, 0 for the model's next free one
    base::EntityId firstElemId = 0; // first element number, 0 for the model's next free one
    EulerMeshGeneratorProperty propKind = EulerMeshGeneratorProperty::Euler;
    base::EntityId propId = 0; // an EulerProp or EulerRegionProp

    // Fields 25 to 32
    EulerMeshGeneratorResize resize = EulerMeshGeneratorResize::None;
    // TableDynamic of the resizing in each direction (resizeTableIdY, resizeTableIdZ resolved from resizeTableIdX)
    base::EntityId resizeTableIdX = 0;
    base::EntityId resizeTableIdY = 0;
    base::EntityId resizeTableIdZ = 0;
    EulerMeshGeneratorRemesh method = EulerMeshGeneratorRemesh::All;

    // Fields 33 to 40
    std::optional<EulerMeshGeneratorBiasStart> bias; // blank: no bias
    std::optional<double> growthX;                   // ratio of the finest to the coarsest element size
    std::optional<double> growthY;
    std::optional<double> growthZ;
    base::EntityId biasIdX = 0; // the EulerMeshBias card of each direction, 0 for none
    base::EntityId biasIdY = 0;
    base::EntityId biasIdZ = 0;

    // Fields 41 to 48: the auxiliary output box of an Adaptive mesh (start point and widths)
    std::optional<double> boxOriginX;
    std::optional<double> boxOriginY;
    std::optional<double> boxOriginZ;
    std::optional<double> boxWidthX;
    std::optional<double> boxWidthY;
    std::optional<double> boxWidthZ;

    // Fields 49 to 56
    base::EntityId frameId = 0; // a coordinate system that places the box, 0 for the basic one

    // Fields 57 to 64
    std::int32_t elemsPerCube = 1;          // guideline for the number of elements per cube
    std::optional<std::int32_t>
        cubeCountX; // number of cubes in each direction (cubeCountY, cubeCountZ resolved from cubeCountX)
    std::optional<std::int32_t> cubeCountY;
    std::optional<std::int32_t> cubeCountZ;
    EulerMeshGeneratorPartition partitionDirection = EulerMeshGeneratorPartition::X;
    std::optional<std::int32_t> partitionCountX; // partition of the cubes for partitionDirection = User
                                                 // (partitionCountY, partitionCountZ resolved from partitionCountX)
    std::optional<std::int32_t> partitionCountY;
    std::optional<std::int32_t> partitionCountZ;
};

} // namespace oor::model
