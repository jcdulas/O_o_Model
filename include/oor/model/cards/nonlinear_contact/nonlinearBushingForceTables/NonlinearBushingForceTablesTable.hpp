#pragma once

#include "oor/model/cards/nonlinear_contact/nonlinearBushingForceTables/NonlinearBushingForceTablesCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct NonlinearBushingForceTablesFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const NonlinearBushingForceTablesCard& card);
    [[nodiscard]] static std::optional<NonlinearBushingForceTablesCard> read(FieldReader& reader);
    static void write(const NonlinearBushingForceTablesCard& card, FieldWriter& writer);
};

// All the NonlinearBushingForceTables cards, each kept whole (CardRows: a matrix of 36 table IDs is not a set of
// columns) next to the column of its id, which is what the query engine reads. The id is the number a
// NonlinearBushingLoad3D names (ReferenceTarget::BushingForceSet, category BushingForceSet) and is unique among the
// NonlinearBushingForceTables: the ID space is the card type's own. The terms are TableDynamicTwoVariables entries in
// the space of the dynamic tables.
class NonlinearBushingForceTablesTable final
    : public TypedTable<NonlinearBushingForceTablesTable, NonlinearBushingForceTablesCard>
{
public:
    static constexpr std::string_view NAME = "NonlinearBushingForceTables";
    static inline const CardTypeInfo INFO{NAME, CardCategory::BushingForceSet, base::IdSpace::PerCardType};
    using Format = NonlinearBushingForceTablesFormat;

    [[nodiscard]] static base::EntityId cardId(const NonlinearBushingForceTablesCard& card) noexcept { return card.id; }
    std::uint32_t append(const NonlinearBushingForceTablesCard& card, base::CardKey key);
    [[nodiscard]] NonlinearBushingForceTablesCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const NonlinearBushingForceTablesCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<NonlinearBushingForceTablesCard> m_cards;
};

} // namespace oor::model
