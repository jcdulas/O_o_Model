#pragma once

#include "oor/model/cards/superelements/superelementUserDofSetList/SuperelementUserDofSetListCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

struct SuperelementUserDofSetListFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const SuperelementUserDofSetListCard& card);
    [[nodiscard]] static std::optional<SuperelementUserDofSetListCard> read(FieldReader& reader);
    static void write(const SuperelementUserDofSetListCard& card, FieldWriter& writer);
};

// All the SuperelementUserDofSetList cards, category Superelement, no ID of their own (IdSpace::None). They are kept
// whole next to columns of their SEIDs and set names.
class SuperelementUserDofSetListTable final
    : public TypedTable<SuperelementUserDofSetListTable, SuperelementUserDofSetListCard>
{
public:
    static constexpr std::string_view NAME = "SuperelementUserDofSetList";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Superelement, base::IdSpace::None};
    using Format = SuperelementUserDofSetListFormat;

    [[nodiscard]] static base::EntityId cardId(const SuperelementUserDofSetListCard&) noexcept { return 0; }
    std::uint32_t append(const SuperelementUserDofSetListCard& card, base::CardKey key);
    [[nodiscard]] SuperelementUserDofSetListCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const SuperelementUserDofSetListCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t) const { return 0; }
    void setIdAtRow(std::uint32_t, base::EntityId) {}
    // superelementId is a superelement and the points are those of it; the ends of a Through range may not exist.
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& superelementIdColumn() noexcept { return m_superelementId; }
    [[nodiscard]] Column<std::string>& setNameColumn() noexcept { return m_setName; }

private:
    Column<base::EntityId> m_superelementId;
    Column<std::string> m_setName;
    CardRows<SuperelementUserDofSetListCard> m_cards;
};

} // namespace oor::model
