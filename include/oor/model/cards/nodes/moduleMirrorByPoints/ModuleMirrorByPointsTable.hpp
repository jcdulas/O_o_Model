#pragma once

#include "oor/model/cards/nodes/moduleMirrorByPoints/ModuleMirrorByPointsCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct ModuleMirrorByPointsFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const ModuleMirrorByPointsCard& card);
    [[nodiscard]] static std::optional<ModuleMirrorByPointsCard> read(FieldReader& reader);
    static void write(const ModuleMirrorByPointsCard& card, FieldWriter& writer);
};

// All the ModuleMirrorByPoints cards, in the category ModuleMove with the other four moves: the id is unique per card
// type (IdSpace::PerCardType) and a ModuleMoveSequence names it. point1, point2 and point3 are references to points
// (Node or GeomPoint) of the main Bulk Data. The cards are kept whole next to a column of their MVIDs.
class ModuleMirrorByPointsTable final : public TypedTable<ModuleMirrorByPointsTable, ModuleMirrorByPointsCard>
{
public:
    static constexpr std::string_view NAME = "ModuleMirrorByPoints";
    static inline const CardTypeInfo INFO{NAME, CardCategory::ModuleMove, base::IdSpace::PerCardType};
    using Format = ModuleMirrorByPointsFormat;

    [[nodiscard]] static base::EntityId cardId(const ModuleMirrorByPointsCard& card) noexcept { return card.id; }
    std::uint32_t append(const ModuleMirrorByPointsCard& card, base::CardKey key);
    [[nodiscard]] ModuleMirrorByPointsCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const ModuleMirrorByPointsCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<ModuleMirrorByPointsCard> m_cards;
};

} // namespace oor::model
