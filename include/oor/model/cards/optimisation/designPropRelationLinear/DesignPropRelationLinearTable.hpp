#pragma once

#include "oor/model/cards/optimisation/designPropRelationLinear/DesignPropRelationLinearCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct DesignPropRelationLinearFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const DesignPropRelationLinearCard& card);
    [[nodiscard]] static std::optional<DesignPropRelationLinearCard> read(FieldReader& reader);
    static void write(const DesignPropRelationLinearCard& card, FieldWriter& writer);
};

// All the DesignPropRelationLinear cards. The ID is unique among the DesignPropRelationLinear cards
// (IdSpace::PerCardType); the category PropertyRelation is shared with the DesignPropRelationEquation cards, so that a
// renumbering and the propRelationIds of a DesignRespCombined treat the two kinds as one set of numbers. The propId is
// a property of the type kind names, and the DVIDs are design variables.
class DesignPropRelationLinearTable final
    : public TypedTable<DesignPropRelationLinearTable, DesignPropRelationLinearCard>
{
public:
    static constexpr std::string_view NAME = "DesignPropRelationLinear";
    static inline const CardTypeInfo INFO{NAME, CardCategory::PropertyRelation, base::IdSpace::PerCardType};
    using Format = DesignPropRelationLinearFormat;

    [[nodiscard]] static base::EntityId cardId(const DesignPropRelationLinearCard& card) noexcept { return card.id; }
    std::uint32_t append(const DesignPropRelationLinearCard& card, base::CardKey key);
    [[nodiscard]] DesignPropRelationLinearCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const DesignPropRelationLinearCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<DesignPropRelationLinearCard> m_cards;
};

} // namespace oor::model
