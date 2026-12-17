#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// What the patches patchIdA and patchIdB of a ModuleFastener are (the kind field). The enumerators are numbered in the
// order of MODULE_FASTENER_TYPE_WORDS.
enum class ModuleFastenerType : std::uint8_t
{
    Property, // Property: patchIdA and patchIdB are ShellProp (or CompProp) properties that define the patches
    Element   // Elements: patchIdA and patchIdB are shell elements
};

inline constexpr std::array<std::string_view, 2> MODULE_FASTENER_TYPE_WORDS{"Property", "Elements"};

// One ModuleFastener card: a fastener with a material orientation that connects two surface patches that lie in two
// modules (the multi-module counterpart of the Fastener). The patch A is in the module moduleIdA and the patch B in
// moduleIdB; a module is a [model;ModuleSection] section of the deck, a part of the deck, and module 0 (a blank field)
// is the main Bulk Data.
//
// Record: ModuleFastener;id;propId;kind;patchIdA;patchIdB;spotNode;nodeA;nodeB;xStation;yStation;zStation;moduleIdA;
//     moduleIdB
// Fields 12 to 14 are blank. The card belongs in the main Bulk Data (a rule of the deck, not of the card);
// the rules of the Fastener apply.
//
// propId names a FastenerProp of the main Bulk Data and is id when blank, so it is stored resolved. patchIdA and
// patchIdB are IDs of the modules moduleIdA and moduleIdB: properties or elements as kind says; they differ, which can
// only be asked of two patches of the same module, so the card refuses them equal when moduleIdA and moduleIdB are
// equal. spotNode, nodeA and nodeB are grid points that the format puts in the main Bulk Data (module 0), blank when
// not used; xStation, yStation and zStation locate the fastener in the basic system, are all given or all blank and are
// required when neither spotNode nor nodeA is given (as for the Fastener: `location` is empty when blank).
struct ModuleFastenerCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    ModuleFastenerType type = ModuleFastenerType::Property;
    base::EntityId patchIdA = 0;
    base::EntityId patchIdB = 0;
    base::EntityId spotNode = 0;
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;
    std::optional<std::array<double, 3>> location; // xStation, yStation, zStation
    base::EntityId moduleIdA = 0;                  // the module of patchIdA, 0 for the main Bulk Data
    base::EntityId moduleIdB = 0;                  // the module of patchIdB
};

} // namespace oor::model
