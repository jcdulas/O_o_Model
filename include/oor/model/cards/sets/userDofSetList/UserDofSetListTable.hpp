#pragma once

#include "oor/model/cards/sets/userDofSetList/UserDofSetListCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"
#include "oor/model/storage/VariableLengthColumn.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

struct UserDofSetListFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const UserDofSetListCard& card);
    [[nodiscard]] static std::optional<UserDofSetListCard> read(FieldReader& reader);
    static void write(const UserDofSetListCard& card, FieldWriter& writer);
};

// All the UserDofSetList cards. A card has no ID (IdSpace::None): its set name is not an ID. The points of every card
// are one column of (first, last) runs.
class UserDofSetListTable final : public TypedTable<UserDofSetListTable, UserDofSetListCard>
{
public:
    static constexpr std::string_view NAME = "UserDofSetList";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Set, base::IdSpace::None};
    using Format = UserDofSetListFormat;

    [[nodiscard]] static base::EntityId cardId(const UserDofSetListCard&) noexcept { return 0; }
    std::uint32_t append(const UserDofSetListCard& card, base::CardKey key);
    [[nodiscard]] UserDofSetListCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const UserDofSetListCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t) const { return 0; }
    void setIdAtRow(std::uint32_t, base::EntityId) {}
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<std::string>& setNameColumn() noexcept { return m_setName; }
    [[nodiscard]] Column<std::int32_t>& componentsColumn() noexcept { return m_components; }
    [[nodiscard]] VariableLengthColumn<std::array<base::EntityId, 2>>& runsColumn() noexcept { return m_runs; }

private:
    Column<std::string> m_setName;
    Column<std::int32_t> m_components;
    VariableLengthColumn<std::array<base::EntityId, 2>> m_runs;
};

} // namespace oor::model
