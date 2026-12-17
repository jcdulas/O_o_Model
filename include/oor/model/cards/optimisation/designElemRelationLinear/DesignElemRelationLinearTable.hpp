#pragma once

#include "oor/model/cards/optimisation/designElemRelationLinear/DesignElemRelationLinearCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct DesignElemRelationLinearFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const DesignElemRelationLinearCard& card);
    [[nodiscard]] static std::optional<DesignElemRelationLinearCard> read(FieldReader& reader);
    static void write(const DesignElemRelationLinearCard& card, FieldWriter& writer);
};

// All the DesignElemRelationLinear cards. The ID is unique among the DesignElemRelationLinear cards
// (IdSpace::PerCardType); the category ConnectivityRelation is shared with the DesignElemRelationEquation cards, so
// that a renumbering and the DesignRespCombined lists treat the two kinds as one set of numbers. The elemId is an
// element of the type kind names, and the DVIDs are design variables.
class DesignElemRelationLinearTable final
    : public TypedTable<DesignElemRelationLinearTable, DesignElemRelationLinearCard>
{
public:
    static constexpr std::string_view NAME = "DesignElemRelationLinear";
    static inline const CardTypeInfo INFO{NAME, CardCategory::ConnectivityRelation, base::IdSpace::PerCardType};
    using Format = DesignElemRelationLinearFormat;

    [[nodiscard]] static base::EntityId cardId(const DesignElemRelationLinearCard& card) noexcept { return card.id; }
    std::uint32_t append(const DesignElemRelationLinearCard& card, base::CardKey key);
    [[nodiscard]] DesignElemRelationLinearCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const DesignElemRelationLinearCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<DesignElemRelationLinearCard> m_cards;
};

} // namespace oor::model
