#pragma once

#include "oor/model/cards/optimisation/designLoadRelationLinear/DesignLoadRelationLinearCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct DesignLoadRelationLinearFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const DesignLoadRelationLinearCard& card);
    [[nodiscard]] static std::optional<DesignLoadRelationLinearCard> read(FieldReader& reader);
    static void write(const DesignLoadRelationLinearCard& card, FieldWriter& writer);
};

// All the DesignLoadRelationLinear cards. The ID is unique among them (IdSpace::PerCardType, category Other: no card
// names a DesignLoadRelationLinear). The setId is a set of loads (LoadCombinationSet) and the DVIDs are design
// variables (DesignVariable). What attribute1 and attribute2 name depends on the kind: of a PointForceLoad or a
// PointMomentLoad a grid point (Node) and a coordinate system (Coordinate), of a LoadCombination (with fieldName other
// than scaleFactor) a set of loads (LoadCombinationSet). The cards are kept whole next to the columns the query engine
// reads: the ID and the set of loads.
class DesignLoadRelationLinearTable final
    : public TypedTable<DesignLoadRelationLinearTable, DesignLoadRelationLinearCard>
{
public:
    static constexpr std::string_view NAME = "DesignLoadRelationLinear";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Other, base::IdSpace::PerCardType};
    using Format = DesignLoadRelationLinearFormat;

    [[nodiscard]] static base::EntityId cardId(const DesignLoadRelationLinearCard& card) noexcept { return card.id; }
    std::uint32_t append(const DesignLoadRelationLinearCard& card, base::CardKey key);
    [[nodiscard]] DesignLoadRelationLinearCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const DesignLoadRelationLinearCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& setIdColumn() noexcept { return m_setId; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_setId;
    CardRows<DesignLoadRelationLinearCard> m_cards;
};

} // namespace oor::model
