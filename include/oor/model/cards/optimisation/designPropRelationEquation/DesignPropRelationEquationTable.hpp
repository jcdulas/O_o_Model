#pragma once

#include "oor/model/cards/optimisation/designPropRelationEquation/DesignPropRelationEquationCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct DesignPropRelationEquationFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const DesignPropRelationEquationCard& card);
    [[nodiscard]] static std::optional<DesignPropRelationEquationCard> read(FieldReader& reader);
    static void write(const DesignPropRelationEquationCard& card, FieldWriter& writer);
};

// All the DesignPropRelationEquation cards. The ID is unique among the DesignPropRelationEquation cards
// (IdSpace::PerCardType) and in the category PropertyRelation with the DesignPropRelationLinear cards; the propId is a
// property of the type kind names, the equationId a DesignEquation and the DVIDs design variables.
class DesignPropRelationEquationTable final
    : public TypedTable<DesignPropRelationEquationTable, DesignPropRelationEquationCard>
{
public:
    static constexpr std::string_view NAME = "DesignPropRelationEquation";
    static inline const CardTypeInfo INFO{NAME, CardCategory::PropertyRelation, base::IdSpace::PerCardType};
    using Format = DesignPropRelationEquationFormat;

    [[nodiscard]] static base::EntityId cardId(const DesignPropRelationEquationCard& card) noexcept { return card.id; }
    std::uint32_t append(const DesignPropRelationEquationCard& card, base::CardKey key);
    [[nodiscard]] DesignPropRelationEquationCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const DesignPropRelationEquationCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<DesignPropRelationEquationCard> m_cards;
};

} // namespace oor::model
