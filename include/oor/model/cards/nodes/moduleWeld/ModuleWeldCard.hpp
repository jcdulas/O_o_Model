#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// The type of connection of a ModuleWeld (field 4), which decides the layout of the rest of the card. The enumerators
// are numbered in the order of MODULE_WELD_TYPE_WORDS.
enum class ModuleWeldType : std::uint8_t
{
    PartPatch,    // PartPatch: two patches, each defined by a ShellProp property (propIdA in moduleIdA, propIdB in
                  // moduleIdB)
    ElementPatch, // ElemPatch: two patches, each defined by a shell element (shellIdA in moduleIdA, shellIdB in
                  // moduleIdB)
    ElementId,    // ElemIdPatch: one shell element on each patch (or one patch and the point spotNode)
    GridId, // NodeIdPatch: two lists of grid points, one for each patch (nodeA<i> in moduleIdA, nodeB<i> in moduleIdB)
    Align   // AlignedNodes: two vertex grid points, one for each patch (nodeA in moduleIdA, nodeB in moduleIdB)
};

inline constexpr std::array<std::string_view, 5> MODULE_WELD_TYPE_WORDS{"PartPatch", "ElemPatch", "ElemIdPatch",
                                                                        "NodeIdPatch", "AlignedNodes"};

// The types of the two patches of a NodeIdPatch connection (patchTypes, field 7): QuadPatch is a quadrilateral and
// TriaPatch a triangle, one letter for a patch and two for the two patches (a single letter connects a point to a
// patch). The enumerators are numbered in the order of MODULE_WELD_PATCH_TYPE_WORDS.
enum class ModuleWeldPatchTypes : std::uint8_t
{
    QuadQuad,         // QuadQuadPatch
    TriangleTriangle, // TriaTriaPatch
    QuadTriangle,     // QuadTriaPatch
    TriangleQuad,     // TriaQuadPatch
    Quad,             // QuadPatch: a point to a quadrilateral patch
    Triangle          // TriaPatch: a point to a triangular patch
};

inline constexpr std::array<std::string_view, 6> MODULE_WELD_PATCH_TYPE_WORDS{
    "QuadQuadPatch", "TriaTriaPatch", "QuadTriaPatch", "TriaQuadPatch", "QuadPatch", "TriaPatch"};

// One ModuleWeld card: a weld or fastener that connects two surface patches, a point and a patch, or two points,
// between two modules (the multi-module counterpart of the Weld, whose rules apply). A module is a
// [model;ModuleSection] section of the deck, a part of the deck; module 0 (a blank field) is the main Bulk Data.
//
// Record: ModuleWeld;id;propId;spotNode;kind;nodeA;nodeB;patchTypes;matFrameId;patchIdA;patchIdB;spotModuleId;
//     moduleIdA;moduleIdB;nodeA1;xStation;nodeA2;yStation;nodeA3;zStation;nodeA4;nodeA5;nodeA6;nodeA7;nodeA8;nodeB1;
//     nodeB2;nodeB3;nodeB4;nodeB5;nodeB6;nodeB7;nodeB8
// `ida` and `idb` hold propIdA and propIdB or shellIdA and shellIdB. The members of the formats a kind does not have
// stay blank.
//
// A blank matFrameId is -1 (the format default: the element system of the weld; the format takes -1 or more, or a
// blank). A blank module is 0. propId names a WeldProp of the main Bulk Data. The grid points spotNode, nodeA and nodeB
// are in the main Bulk Data (module 0) except where the format says otherwise: for ElemIdPatch spotNode is in the
// module spotModuleId (the format says so for a point to patch connection, which is an ElemIdPatch with a blank
// shellIdB) and for AlignedNodes nodeA is in moduleIdA and nodeB in moduleIdB; the points nodeA<i> and nodeB<i> of a
// NodeIdPatch are in moduleIdA and moduleIdB. xStation, yStation and zStation locate the weld in the basic system, are
// all given or all blank and are required when neither spotNode nor nodeA is given (as for the Weld: `location` is
// empty when blank). The card belongs in the main Bulk Data (a rule of the deck, not of the card).
struct ModuleWeldCard
{
    static constexpr base::EntityId NO_MAT_FRAME_ID = -1;
    static constexpr std::size_t GRID_COUNT = 8;

    base::EntityId id = 0;
    base::EntityId propId = 0;
    base::EntityId spotNode = 0;
    ModuleWeldType type = ModuleWeldType::PartPatch;
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;
    std::optional<ModuleWeldPatchTypes> patchTypes; // NodeIdPatch only; empty otherwise
    base::EntityId matFrameId = NO_MAT_FRAME_ID;
    base::EntityId patchIdA = 0; // propIdA or shellIdA
    base::EntityId patchIdB =
        0; // propIdB or shellIdB; blank for an ElemIdPatch that connects the point spotNode to the patch A
    base::EntityId spotModuleId = 0; // the module of spotNode, ElemIdPatch only
    base::EntityId moduleIdA = 0;    // the module of the patch A
    base::EntityId moduleIdB = 0;    // the module of the patch B
    std::optional<std::array<double, 3>> location;      // xStation yStation zStation: PartPatch and ElemPatch only
    std::array<base::EntityId, GRID_COUNT> nodesA = {}; // NodeIdPatch: nodeA1 to nodeA8
    std::array<base::EntityId, GRID_COUNT> nodesB = {}; // NodeIdPatch: nodeB1 to nodeB8
};

} // namespace oor::model
