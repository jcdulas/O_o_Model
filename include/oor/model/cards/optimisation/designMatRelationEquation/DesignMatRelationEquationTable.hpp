#pragma once

#include "oor/model/cards/optimisation/designMatRelationEquation/DesignMatRelationEquationCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct DesignMatRelationEquationFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const DesignMatRelationEquationCard& card);
    [[nodiscard]] static std::optional<DesignMatRelationEquationCard> read(FieldReader& reader);
    static void write(const DesignMatRelationEquationCard& card, FieldWriter& writer);
};

// All the DesignMatRelationEquation cards. The ID is unique among the DesignMatRelationEquation cards
// (IdSpace::PerCardType) and in the category MaterialRelation with the DesignMatRelationLinear cards; the matId is a
// material of the type kind names, the equationId a DesignEquation and the DVIDs design variables.
class DesignMatRelationEquationTable final
    : public TypedTable<DesignMatRelationEquationTable, DesignMatRelationEquationCard>
{
public:
    static constexpr std::string_view NAME = "DesignMatRelationEquation";
    static inline const CardTypeInfo INFO{NAME, CardCategory::MaterialRelation, base::IdSpace::PerCardType};
    using Format = DesignMatRelationEquationFormat;

    [[nodiscard]] static base::EntityId cardId(const DesignMatRelationEquationCard& card) noexcept { return card.id; }
    std::uint32_t append(const DesignMatRelationEquationCard& card, base::CardKey key);
    [[nodiscard]] DesignMatRelationEquationCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const DesignMatRelationEquationCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<DesignMatRelationEquationCard> m_cards;
};

} // namespace oor::model
