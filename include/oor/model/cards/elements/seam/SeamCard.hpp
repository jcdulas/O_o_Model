#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace oor::model
{

// patchKind of a Seam: what the four patch numbers patchAStart, patchBStart, patchAEnd and patchBEnd name. A blank
// patchKind is ShellProp.
enum class SeamPatchType : std::uint8_t
{
    Property, // ShellProp (the default): property IDs of ShellProp cards
    Element   // Elements: element IDs
};

inline constexpr std::array<std::string_view, 2> SEAM_PATCH_TYPE_WORDS{"ShellProp", "Elements"};

// How a Seam gives the start and the end of the seam: by the grid points startNode and endNode, or by the coordinates
// startX startY startZ and endX endY endZ (the alternate format of the format).
enum class SeamEnds : std::uint8_t
{
    GridPoints,
    Coordinates
};

// One Seam card: a seam that connects two surface patches (shell elements).
//
// Record: Seam;id;propId;seamLine;patchKind;patchAStart;patchBStart;patchAEnd;patchBEnd;startNode;startX;endNode;
//     startY;startZ;endX;endY;endZ
//
// propId names a SeamProp. seamLine names the seam line (up to eight characters, no blank; blank is nothing): the seam
// elements of one line are continuous where their ends coincide. The alternate form has no seamLine in the format
// ; the card keeps one that a deck writes there rather than refuse it. patchKind says what the patch numbers are
// (ShellProp by default).
//
// patchAStart and patchBStart define the patches A and B, or their start for a tailored blank; patchAEnd and patchBEnd
// their end. patchAStart is required. With patchKind ShellProp a patchBStart that is blank or equal to patchAStart
// makes the patch two-sided, and so for the end; with patchKind Elements patchBStart is required and differs from
// patchAStart, and patchAEnd and patchBEnd differ when both are given. A blank patchBStart, patchAEnd or patchBEnd is
// 0.
//
// startNode and endNode are the piercing points on the patches of the start and the end (positive when given). In the
// alternate form the six coordinates are reals or blank and the format gives no default for a blank one, so the card
// keeps a blank as nothing; at least one of the six must be given, because a card with none would read back as the
// first form. `ends` says which form the card is: the other form's members are blank (0 for the grid points, nothing
// for the coordinates).
struct SeamCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::string seamLine;
    SeamPatchType patchKind = SeamPatchType::Property;
    base::EntityId patchAStart = 0;
    base::EntityId patchBStart = 0;
    base::EntityId patchAEnd = 0;
    base::EntityId patchBEnd = 0;
    SeamEnds ends = SeamEnds::GridPoints;
    std::array<base::EntityId, 2> nodes = {};      // startNode and endNode; 0 in the coordinate form
    std::array<std::optional<double>, 3> startXyz; // startX, startY, startZ; blank in the grid-point form
    std::array<std::optional<double>, 3> endXyz;   // endX, endY, endZ; blank in the grid-point form

    [[nodiscard]] bool hasCoordinates() const noexcept { return ends == SeamEnds::Coordinates; }
};

} // namespace oor::model
