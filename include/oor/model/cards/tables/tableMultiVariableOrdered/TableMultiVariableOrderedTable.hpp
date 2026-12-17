#pragma once

#include "oor/model/cards/tables/tableMultiVariableOrdered/TableMultiVariableOrderedCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct TableMultiVariableOrderedFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const TableMultiVariableOrderedCard& card);
    [[nodiscard]] static std::optional<TableMultiVariableOrderedCard> read(FieldReader& reader);
    static void write(const TableMultiVariableOrderedCard& card, FieldWriter& writer);
};

// All the TableMultiVariableOrdered cards, in the category MultiDimensionalTable: the id is unique per card type
// (IdSpace::PerCardType) and is what the SOL 400 materials, the contact cards and a GeneralFrame name. The cards are
// kept whole (CardRows) next to a column of their ITIDs. A TableMultiVariableOrdered names no other card: the
// belowRangeTableId and aboveRangeTableId of its variables are not used by the program, so they are not visited.
class TableMultiVariableOrderedTable final
    : public TypedTable<TableMultiVariableOrderedTable, TableMultiVariableOrderedCard>
{
public:
    static constexpr std::string_view NAME = "TableMultiVariableOrdered";
    static inline const CardTypeInfo INFO{NAME, CardCategory::MultiDimensionalTable, base::IdSpace::PerCardType};
    using Format = TableMultiVariableOrderedFormat;

    [[nodiscard]] static base::EntityId cardId(const TableMultiVariableOrderedCard& card) noexcept { return card.id; }
    std::uint32_t append(const TableMultiVariableOrderedCard& card, base::CardKey key);
    [[nodiscard]] TableMultiVariableOrderedCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const TableMultiVariableOrderedCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t, ReferenceVisitor&) override {
    } // a TableMultiVariableOrdered refers to no other card

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<TableMultiVariableOrderedCard> m_cards;
};

} // namespace oor::model
