#pragma once

#include "oor/model/cards/sets/idList/IdListCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"
#include "oor/model/storage/VariableLengthColumn.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace oor::model
{

struct IdListFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const IdListCard& card);
    [[nodiscard]] static std::optional<IdListCard> read(FieldReader& reader);
    static void write(const IdListCard& card, FieldWriter& writer);
};

// All the IdList cards, in the category Set. The ID is a set ID shared by the cards that have it (IdSpace::Group);
// the ReferenceTarget::Set of other cards resolves to it. The IDs of every card are one column of (first, last) runs.
// The members are grid points or elements, which the card cannot tell, so it visits none of them. The renumbering and
// the reference check find what a set lists from the cards that name it (references/SetMemberUses.hpp) and follow or
// look up its members there; the members of a set that no known user names are left alone.
class IdListTable final : public TypedTable<IdListTable, IdListCard>
{
public:
    static constexpr std::string_view NAME = "IdList";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Set, base::IdSpace::Group};
    using Format = IdListFormat;
    // The skin keyword in field 2.
    static constexpr std::string_view SKIN = "SkinElems";

    [[nodiscard]] static base::EntityId cardId(const IdListCard& card) noexcept { return card.id; }
    std::uint32_t append(const IdListCard& card, base::CardKey key);
    [[nodiscard]] IdListCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const IdListCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<std::uint8_t>& skinColumn() noexcept { return m_skin; }
    [[nodiscard]] VariableLengthColumn<std::array<base::EntityId, 2>>& runsColumn() noexcept { return m_runs; }

private:
    Column<base::EntityId> m_id;
    Column<std::uint8_t> m_skin;
    VariableLengthColumn<std::array<base::EntityId, 2>> m_runs;
};

} // namespace oor::model
