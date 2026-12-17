#pragma once

#include "oor/model/cards/superelements/superelementDesignRespCombined/SuperelementDesignRespCombinedCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct SuperelementDesignRespCombinedFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const SuperelementDesignRespCombinedCard& card);
    [[nodiscard]] static std::optional<SuperelementDesignRespCombinedCard> read(FieldReader& reader);
    static void write(const SuperelementDesignRespCombinedCard& card, FieldWriter& writer);
};

// All the SuperelementDesignRespCombined cards, filed under their ID (IdSpace::PerCardType, category DesignResponse
// like DesignRespCombined). The cards are kept whole next to a column of their IDs.
class SuperelementDesignRespCombinedTable final
    : public TypedTable<SuperelementDesignRespCombinedTable, SuperelementDesignRespCombinedCard>
{
public:
    static constexpr std::string_view NAME = "SuperelementDesignRespCombined";
    static inline const CardTypeInfo INFO{NAME, CardCategory::DesignResponse, base::IdSpace::PerCardType};
    using Format = SuperelementDesignRespCombinedFormat;

    [[nodiscard]] static base::EntityId cardId(const SuperelementDesignRespCombinedCard& card) noexcept
    {
        return card.id;
    }
    std::uint32_t append(const SuperelementDesignRespCombinedCard& card, base::CardKey key);
    [[nodiscard]] SuperelementDesignRespCombinedCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const SuperelementDesignRespCombinedCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    // equationId is a DesignEquation of this model; every item names a superelement and what it holds.
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<SuperelementDesignRespCombinedCard> m_cards;
};

} // namespace oor::model
