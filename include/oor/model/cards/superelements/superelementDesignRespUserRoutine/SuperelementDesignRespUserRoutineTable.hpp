#pragma once

#include "oor/model/cards/superelements/superelementDesignRespUserRoutine/SuperelementDesignRespUserRoutineCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct SuperelementDesignRespUserRoutineFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const SuperelementDesignRespUserRoutineCard& card);
    [[nodiscard]] static std::optional<SuperelementDesignRespUserRoutineCard> read(FieldReader& reader);
    static void write(const SuperelementDesignRespUserRoutineCard& card, FieldWriter& writer);
};

// All the SuperelementDesignRespUserRoutine cards, filed under their ID (IdSpace::PerCardType, category DesignResponse
// like DesignRespUserRoutine). The cards are kept whole next to a column of their IDs.
class SuperelementDesignRespUserRoutineTable final
    : public TypedTable<SuperelementDesignRespUserRoutineTable, SuperelementDesignRespUserRoutineCard>
{
public:
    static constexpr std::string_view NAME = "SuperelementDesignRespUserRoutine";
    static inline const CardTypeInfo INFO{NAME, CardCategory::DesignResponse, base::IdSpace::PerCardType};
    using Format = SuperelementDesignRespUserRoutineFormat;

    [[nodiscard]] static base::EntityId cardId(const SuperelementDesignRespUserRoutineCard& card) noexcept
    {
        return card.id;
    }
    std::uint32_t append(const SuperelementDesignRespUserRoutineCard& card, base::CardKey key);
    [[nodiscard]] SuperelementDesignRespUserRoutineCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const SuperelementDesignRespUserRoutineCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    // Every item names a superelement and what it holds.
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<SuperelementDesignRespUserRoutineCard> m_cards;
};

} // namespace oor::model
