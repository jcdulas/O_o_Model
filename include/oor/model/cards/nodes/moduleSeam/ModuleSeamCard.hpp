#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace oor::model
{

// patchKind of a ModuleSeam: what the four patch numbers startPatchIdA, startPatchIdB, endPatchIdA and endPatchIdB
// name. A blank patchKind is ShellProp. The enumerators are numbered in the order of MODULE_SEAM_PATCH_TYPE_WORDS.
enum class ModuleSeamPatchType : std::uint8_t
{
    Property, // ShellProp (the default): property IDs of ShellProp cards
    Element   // Elements: element IDs
};

inline constexpr std::array<std::string_view, 2> MODULE_SEAM_PATCH_TYPE_WORDS{"ShellProp", "Elements"};

// How a ModuleSeam gives the start and the end of the seam: by the grid points startNode and endNode, or by the
// coordinates xStation yStation zStation and xEnd yEnd zEnd (the alternate format of the format).
enum class ModuleSeamEnds : std::uint8_t
{
    GridPoints,
    Coordinates
};

// One ModuleSeam card: a seam that connects two surface patches (shell elements) that lie in two modules (the
// multi-module counterpart of the Seam, whose rules apply). The patch A is in the module moduleIdA and the patch B in
// moduleIdB; a module is a [model;ModuleSection] section of the deck, a part of the deck, and module 0 (a blank field)
// is the main Bulk Data.
//
// Record: ModuleSeam;id;propId;seamLineName;patchKind;startPatchIdA;startPatchIdB;endPatchIdA;endPatchIdB;startNode;
//     xStation;endNode;yStation;zStation;xEnd;yEnd;zEnd;moduleIdA;moduleIdB
// In the first form fields 11 to 14 are blank. The card belongs in the main Bulk Data (a rule of the deck,
// not of the card).
//
// propId names a SeamProp of the main Bulk Data. seamLineName names the seam line (up to eight characters, no blank;
// blank is nothing); the alternate form has no seamLineName in the format, and the card keeps one that a deck writes
// there rather than refuse it (as the Seam does). patchKind says what the patch numbers are (ShellProp by default).
// startPatchIdA and startPatchIdB define the patches A and B, or their start for a tailored blank, in the modules
// moduleIdA and moduleIdB; endPatchIdA and endPatchIdB their end, in the same modules. startPatchIdA is required. With
// patchKind ShellProp a startPatchIdB that is blank or equal to startPatchIdA makes the patch two-sided, and so for
// the end; with patchKind Elements startPatchIdB is required and differs from startPatchIdA, and endPatchIdA and
// endPatchIdB differ when both are given. The format says "differ" with no regard to the modules; two patches of two
// modules may have the same number, so the rule is asked of the numbers of one module. A blank startPatchIdB,
// endPatchIdA or endPatchIdB is 0.
//
// startNode and endNode are the piercing points on the patches of the start and the end, in the main Bulk Data (module
// 0): positive when the first form is used. In the alternate form the six coordinates are reals or blank and the format
// gives no default for a blank one, so the card keeps a blank as nothing; at least one of the six must be given,
// because a card with none would read back as the first form. `ends` says which form the card is: the other form's
// members are blank (0 for the grid points, nothing for the coordinates).
struct ModuleSeamCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::string seamLineName;
    ModuleSeamPatchType patchKind = ModuleSeamPatchType::Property;
    base::EntityId startPatchIdA = 0;
    base::EntityId startPatchIdB = 0;
    base::EntityId endPatchIdA = 0;
    base::EntityId endPatchIdB = 0;
    ModuleSeamEnds ends = ModuleSeamEnds::GridPoints;
    base::EntityId startNode = 0;                  // the first form; 0 in the coordinate form
    base::EntityId endNode = 0;                    // the first form; 0 in the coordinate form
    std::array<std::optional<double>, 3> startXyz; // xStation, yStation, zStation; blank in the grid-point form
    std::array<std::optional<double>, 3> endXyz;   // xEnd, yEnd, zEnd; blank in the grid-point form
    base::EntityId moduleIdA = 0; // the module of startPatchIdA and endPatchIdA, 0 for the main Bulk Data
    base::EntityId moduleIdB = 0; // the module of startPatchIdB and endPatchIdB

    [[nodiscard]] bool hasCoordinates() const noexcept { return ends == ModuleSeamEnds::Coordinates; }
};

} // namespace oor::model
