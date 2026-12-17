#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/aero/AeroSupport.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace oor::model
{

// The mesh an AeroForceVector is given on: the aerodynamic mesh (the ks-set, a matrix of forces named by
// matrixName) or the structural mesh (the g-set, a load set named by loadSetId). The enumerators are numbered in the
// order of AERO_FORCE_VECTOR_MESH_WORDS.
enum class AeroForceVectorMesh : std::uint8_t
{
    Aero,
    Struct
};

inline constexpr std::array<std::string_view, 2> AERO_FORCE_VECTOR_MESH_WORDS{"AeroMesh", "Structure"};

// The word of the perUnitPressure field.
inline constexpr std::string_view AERO_FORCE_VECTOR_PER_PRESSURE_WORD = "PerDynamicPressure";

// One AeroForceVector card: a vector of forces, absolute or per unit dynamic pressure, that goes with one control
// vector of the aerodynamic configuration and is used by the static aeroelastic trim. The AeroConfigurationName the
// card belongs to is chosen by the Case Control, and the program expects a card for each Mach number and symmetry the
// analysis uses.
//
// Record: AeroForceVector;machNumber;symmetricXz;symmetricXy;controlVectorId;mesh;loadSetId;matrixName;
//     perUnitPressure
// machNumber is zero or more and not 1.0 (`checkForceMach`). symmetricXz and symmetricXy are one of Symmetric,
// Asymmetric and Antisymmetric, the symmetry of the force vector about the xz and the xy planes
// (`FORCE_SYMMETRY_WORDS`); the format gives no default or blank for them, so both are required, as is controlVectorId,
// the number of the AeroControlVector with the control parameters. mesh is AeroUnsteadyParams or Structure and, with no
// default in the format, is required. It selects which of the next fields is used.
//
// With AeroUnsteadyParams the forces are the matrix of the DirectMatrixAeroK card that matrixName names (required), and
// loadSetId is not used: it must be blank. The perUnitPressure field is not used either (the forces of a
// DirectMatrixAeroK are always multiplied by the dynamic pressure); the format only says that it is ignored, so the
// card keeps a perUnitPressure that is written there.
//
// With Structure the forces are a load set, loadSetId, a positive number (required: any static load a deck can select,
// such as PointForceLoadAlongLine, FacePressureLoad or LoadCombination), and matrixName is not used: it must be blank.
// perUnitPressure is the word perUnitPressure or blank; with it the loads are multiplied by the dynamic pressure,
// without it they are absolute.
//
// A field that the mesh does not select is refused when it has a value (perUnitPressure excepted, see above).
//
// matrixName is a name, not a reference: it is kept as written and a check of the model matches it with the
// names of the DirectMatrixAeroK cards without regard to the case. loadSetId is the ID of a load set
// (ReferenceTarget::LoadCombinationSet), blank (0) for AeroUnsteadyParams.
struct AeroForceVectorCard
{
    double machNumber = 0.0;
    ForceSymmetry symmetricXz = ForceSymmetry::Symmetric;
    ForceSymmetry symmetricXy = ForceSymmetry::Symmetric;
    base::EntityId controlVectorId = 0; // an AeroControlVector
    AeroForceVectorMesh mesh = AeroForceVectorMesh::Aero;
    base::EntityId loadSetId = 0;          // a load set, Structure only
    std::optional<std::string> matrixName; // the name of a DirectMatrixAeroK matrix, AeroUnsteadyParams only
    bool perUnitPressure =
        false; // perUnitPressure written: the loads of a Structure mesh are per unit dynamic pressure
};

} // namespace oor::model
