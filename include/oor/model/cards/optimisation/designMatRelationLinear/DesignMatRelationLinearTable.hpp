#pragma once

#include "oor/model/cards/optimisation/designMatRelationLinear/DesignMatRelationLinearCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct DesignMatRelationLinearFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const DesignMatRelationLinearCard& card);
    [[nodiscard]] static std::optional<DesignMatRelationLinearCard> read(FieldReader& reader);
    static void write(const DesignMatRelationLinearCard& card, FieldWriter& writer);
};

// All the DesignMatRelationLinear cards. The ID is unique among the DesignMatRelationLinear cards
// (IdSpace::PerCardType); the category MaterialRelation is shared with the DesignMatRelationEquation cards, so that a
// renumbering and the DesignRespCombined lists treat the two kinds as one set of numbers. The matId is a material of
// the type kind names, and the DVIDs are design variables.
class DesignMatRelationLinearTable final : public TypedTable<DesignMatRelationLinearTable, DesignMatRelationLinearCard>
{
public:
    static constexpr std::string_view NAME = "DesignMatRelationLinear";
    static inline const CardTypeInfo INFO{NAME, CardCategory::MaterialRelation, base::IdSpace::PerCardType};
    using Format = DesignMatRelationLinearFormat;

    [[nodiscard]] static base::EntityId cardId(const DesignMatRelationLinearCard& card) noexcept { return card.id; }
    std::uint32_t append(const DesignMatRelationLinearCard& card, base::CardKey key);
    [[nodiscard]] DesignMatRelationLinearCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const DesignMatRelationLinearCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<DesignMatRelationLinearCard> m_cards;
};

} // namespace oor::model
