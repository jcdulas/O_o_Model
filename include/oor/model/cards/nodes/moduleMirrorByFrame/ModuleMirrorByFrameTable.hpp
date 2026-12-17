#pragma once

#include "oor/model/cards/nodes/moduleMirrorByFrame/ModuleMirrorByFrameCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct ModuleMirrorByFrameFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const ModuleMirrorByFrameCard& card);
    [[nodiscard]] static std::optional<ModuleMirrorByFrameCard> read(FieldReader& reader);
    static void write(const ModuleMirrorByFrameCard& card, FieldWriter& writer);
};

// All the ModuleMirrorByFrame cards, in the category ModuleMove with the other four moves: the id is unique per card
// type (IdSpace::PerCardType) and a ModuleMoveSequence names it. frameId is a reference to a coordinate system and
// referenceNode to a point (Node or GeomPoint) of the main Bulk Data. The cards are kept whole next to a column of
// their MVIDs.
class ModuleMirrorByFrameTable final : public TypedTable<ModuleMirrorByFrameTable, ModuleMirrorByFrameCard>
{
public:
    static constexpr std::string_view NAME = "ModuleMirrorByFrame";
    static inline const CardTypeInfo INFO{NAME, CardCategory::ModuleMove, base::IdSpace::PerCardType};
    using Format = ModuleMirrorByFrameFormat;

    [[nodiscard]] static base::EntityId cardId(const ModuleMirrorByFrameCard& card) noexcept { return card.id; }
    std::uint32_t append(const ModuleMirrorByFrameCard& card, base::CardKey key);
    [[nodiscard]] ModuleMirrorByFrameCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const ModuleMirrorByFrameCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<ModuleMirrorByFrameCard> m_cards;
};

} // namespace oor::model
