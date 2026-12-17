#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

namespace oor::model
{

enum class PropertyIdListType : std::uint8_t
{
    SolidProp,
    ShellProp,
    ShearPanelProp,
    BarProp,
    BeamProp,
    WeldProp
};

inline constexpr std::array<std::string_view, 6> PROPERTY_LIST_SET_TYPE_WORDS{
    "SolidProp", "ShellProp", "ShearPanelProp", "BarProp", "BeamProp", "WeldProp"};

// One PropertyIdList card: a list of property IDs of one type, which a FatigueDefinition (the fatigue definition)
// names.
//
// Record: PropertyIdList;id;entityClass;type;<propIds: propId>
// entityClass is the word Property, required and with no other value (it has no default); the card writes it
// and keeps no member for it. type is the property type the IDs belong to. The list is kept as written in `ids`: single
// IDs and "first Through last" ranges, in order. A Through may not be the first or the last field of a line of the card
// (not in the fifth or ninth column of the first line, nor in the second or ninth of a continuation line):
// the writer sees to it, the reader does not mind where the word is, as for the other lists. The ID is a set ID in the
// space of the IdList, AeroPrismNodeSet and TypedIdList cards (IdSpace::Group: the format calls it
// unique, and a rule between cards can say so).
struct PropertyIdListCard
{
    base::EntityId id = 0;
    PropertyIdListType type = PropertyIdListType::SolidProp;
    std::vector<IdRun> ids;

    [[nodiscard]] bool operator==(const PropertyIdListCard&) const noexcept = default;
};

} // namespace oor::model
