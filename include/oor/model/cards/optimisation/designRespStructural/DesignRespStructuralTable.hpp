#pragma once

#include "oor/model/cards/optimisation/designRespStructural/DesignRespStructuralCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct DesignRespStructuralFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const DesignRespStructuralCard& card);
    [[nodiscard]] static std::optional<DesignRespStructuralCard> read(FieldReader& reader);
    static void write(const DesignRespStructuralCard& card, FieldWriter& writer);
};

// All the DesignRespStructural cards. The ID is in the number space the three response cards share (category
// DesignResponse, IdSpace::PerCardType: the check `design.response-id-repeated` reports a number two of them have);
// what the numbers of the attributes name depends on the type of response (`DesignRespStructuralReferences.hpp`).
class DesignRespStructuralTable final : public TypedTable<DesignRespStructuralTable, DesignRespStructuralCard>
{
public:
    static constexpr std::string_view NAME = "DesignRespStructural";
    static inline const CardTypeInfo INFO{NAME, CardCategory::DesignResponse, base::IdSpace::PerCardType};
    using Format = DesignRespStructuralFormat;

    [[nodiscard]] static base::EntityId cardId(const DesignRespStructuralCard& card) noexcept { return card.id; }
    std::uint32_t append(const DesignRespStructuralCard& card, base::CardKey key);
    [[nodiscard]] DesignRespStructuralCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const DesignRespStructuralCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<DesignRespStructuralCard> m_cards;
};

} // namespace oor::model
