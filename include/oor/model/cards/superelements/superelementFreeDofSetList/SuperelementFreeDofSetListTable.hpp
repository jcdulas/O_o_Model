#pragma once

#include "oor/model/cards/superelements/superelementFreeDofSetList/SuperelementFreeDofSetListCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct SuperelementFreeDofSetListFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const SuperelementFreeDofSetListCard& card);
    [[nodiscard]] static std::optional<SuperelementFreeDofSetListCard> read(FieldReader& reader);
    static void write(const SuperelementFreeDofSetListCard& card, FieldWriter& writer);
};

// All the SuperelementFreeDofSetList cards, category Superelement, no ID of their own (IdSpace::None). They are kept
// whole next to a column of their SEIDs.
class SuperelementFreeDofSetListTable final
    : public TypedTable<SuperelementFreeDofSetListTable, SuperelementFreeDofSetListCard>
{
public:
    static constexpr std::string_view NAME = "SuperelementFreeDofSetList";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Superelement, base::IdSpace::None};
    using Format = SuperelementFreeDofSetListFormat;

    [[nodiscard]] static base::EntityId cardId(const SuperelementFreeDofSetListCard&) noexcept { return 0; }
    std::uint32_t append(const SuperelementFreeDofSetListCard& card, base::CardKey key);
    [[nodiscard]] SuperelementFreeDofSetListCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const SuperelementFreeDofSetListCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t) const { return 0; }
    void setIdAtRow(std::uint32_t, base::EntityId) {}
    // superelementId is a superelement and the points are those of it. The alternate forms accept points that do not
    // exist, so every point is looked up as the end of a range is.
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& superelementIdColumn() noexcept { return m_superelementId; }

private:
    Column<base::EntityId> m_superelementId;
    CardRows<SuperelementFreeDofSetListCard> m_cards;
};

} // namespace oor::model
