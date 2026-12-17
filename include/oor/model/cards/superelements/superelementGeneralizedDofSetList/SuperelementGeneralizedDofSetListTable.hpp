#pragma once

#include "oor/model/cards/superelements/superelementGeneralizedDofSetList/SuperelementGeneralizedDofSetListCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct SuperelementGeneralizedDofSetListFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const SuperelementGeneralizedDofSetListCard& card);
    [[nodiscard]] static std::optional<SuperelementGeneralizedDofSetListCard> read(FieldReader& reader);
    static void write(const SuperelementGeneralizedDofSetListCard& card, FieldWriter& writer);
};

// All the SuperelementGeneralizedDofSetList cards, category Superelement, no ID of their own (IdSpace::None). They are
// kept whole next to a column of their SEIDs.
class SuperelementGeneralizedDofSetListTable final
    : public TypedTable<SuperelementGeneralizedDofSetListTable, SuperelementGeneralizedDofSetListCard>
{
public:
    static constexpr std::string_view NAME = "SuperelementGeneralizedDofSetList";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Superelement, base::IdSpace::None};
    using Format = SuperelementGeneralizedDofSetListFormat;

    [[nodiscard]] static base::EntityId cardId(const SuperelementGeneralizedDofSetListCard&) noexcept { return 0; }
    std::uint32_t append(const SuperelementGeneralizedDofSetListCard& card, base::CardKey key);
    [[nodiscard]] SuperelementGeneralizedDofSetListCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const SuperelementGeneralizedDofSetListCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t) const { return 0; }
    void setIdAtRow(std::uint32_t, base::EntityId) {}
    // superelementId is a superelement and the points are those of it; the ends of a Through range may not exist.
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& superelementIdColumn() noexcept { return m_superelementId; }

private:
    Column<base::EntityId> m_superelementId;
    CardRows<SuperelementGeneralizedDofSetListCard> m_cards;
};

} // namespace oor::model
