#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nodes/ModuleBoundarySupport.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

enum class ModuleBulkOptionsType : std::uint8_t
{
    Primary,               // Primary (the default): a module with grid points of its own
    Repeat,                // Repeat: a copy of a primary module, moved or mirrored
    Mirror,                // Mirror: a copy of a primary module, mirrored
    Move,                  // Move: a primary or copied module placed by a ModuleMoveSequence entry
    External,              // External: a module made by an earlier run (ExternalModuleOutput)
    ExternalBinaryResults, // the same, from a binary results file
    ExternalMatrixFile     // the same, from a matrix file
};

// How the boundary points between modules are searched for (the method field). Numbered in the order of
// MODULE_BULK_METHOD_WORDS.
enum class ModuleBulkOptionsMethod : std::uint8_t
{
    Auto,  // Automatic: by position, within the tolerance
    Manual // Manual (the default): only the points that ModuleConnection entries connect
};

inline constexpr std::array<std::string_view, 2> MODULE_BULK_METHOD_WORDS{"Automatic", "Manual"};

// One ModuleBulkOptions card: the type of a module and how the boundary between modules is searched (SOLs 101, 103 to
// 112).
//
// Record: ModuleBulkOptions;id;kind;sourceModuleId;method;tolerance;unitNumber
// id is a module number (a positive integer) or the word All, which gives method and tolerance to every module that has
// no ModuleBulkOptions of its own: with All, kind and sourceModuleId are blank (the card keeps no difference between a
// blank kind and Primary, so an All card with kind Primary is accepted). sourceModuleId is the module a copy is made
// from (kind Repeat, Mirror or Move with sourceModuleId above 0 and not id; the card does not refuse a sourceModuleId
// the format says is unused). A tolerance of 0.0 is the default: the value of the Parameter ConnectionTolerance
// (1.0E-5), taken when the boundary is searched; the format states no range for it. unitNumber is the Fortran unit of
// the binary results file or the matrix file of an external module of either file type (0 when blank).
//
// The module numbers (id, sourceModuleId) are plain integers: a module is a [model;ModuleSection] section, which the
// library keeps as text. The card belongs in the main Bulk Data and is meaningful only when the deck has modules; the
// reader keeps it wherever it stands and a check can tell where.
struct ModuleBulkOptionsCard
{
    ModuleOrAll module;                                          // id: the module, or All
    ModuleBulkOptionsType kind = ModuleBulkOptionsType::Primary; // kind
    base::EntityId sourceModuleId = 0; // sourceModuleId: the module of which this one is a copy, 0 when blank
    ModuleBulkOptionsMethod method = ModuleBulkOptionsMethod::Manual;
    double tolerance = 0.0;        // tolerance: 0.0 takes the value of Parameter ConnectionTolerance
    base::EntityId unitNumber = 0; // unitNumber: 0 when blank

    [[nodiscard]] bool operator==(const ModuleBulkOptionsCard&) const noexcept = default;
};

} // namespace oor::model
