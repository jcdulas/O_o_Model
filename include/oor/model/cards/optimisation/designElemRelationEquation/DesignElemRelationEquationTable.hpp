#pragma once

#include "oor/model/cards/optimisation/designElemRelationEquation/DesignElemRelationEquationCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct DesignElemRelationEquationFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const DesignElemRelationEquationCard& card);
    [[nodiscard]] static std::optional<DesignElemRelationEquationCard> read(FieldReader& reader);
    static void write(const DesignElemRelationEquationCard& card, FieldWriter& writer);
};

// All the DesignElemRelationEquation cards. The ID is unique among the DesignElemRelationEquation cards
// (IdSpace::PerCardType) and in the category ConnectivityRelation with the DesignElemRelationLinear cards; the elemId
// is an element of the type kind names, the equationId a DesignEquation and the DVIDs design variables.
class DesignElemRelationEquationTable final
    : public TypedTable<DesignElemRelationEquationTable, DesignElemRelationEquationCard>
{
public:
    static constexpr std::string_view NAME = "DesignElemRelationEquation";
    static inline const CardTypeInfo INFO{NAME, CardCategory::ConnectivityRelation, base::IdSpace::PerCardType};
    using Format = DesignElemRelationEquationFormat;

    [[nodiscard]] static base::EntityId cardId(const DesignElemRelationEquationCard& card) noexcept { return card.id; }
    std::uint32_t append(const DesignElemRelationEquationCard& card, base::CardKey key);
    [[nodiscard]] DesignElemRelationEquationCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const DesignElemRelationEquationCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<DesignElemRelationEquationCard> m_cards;
};

} // namespace oor::model
