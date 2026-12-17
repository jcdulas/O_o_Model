#pragma once

#include "oor/model/cards/optimisation/designRespUserRoutine/DesignRespUserRoutineCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct DesignRespUserRoutineFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const DesignRespUserRoutineCard& card);
    [[nodiscard]] static std::optional<DesignRespUserRoutineCard> read(FieldReader& reader);
    static void write(const DesignRespUserRoutineCard& card, FieldWriter& writer);
};

// All the DesignRespUserRoutine cards. The ID is in the number space the three response cards share (category
// DesignResponse, IdSpace::PerCardType); the groups name design variables, responses, relations and grid points.
class DesignRespUserRoutineTable final : public TypedTable<DesignRespUserRoutineTable, DesignRespUserRoutineCard>
{
public:
    static constexpr std::string_view NAME = "DesignRespUserRoutine";
    static inline const CardTypeInfo INFO{NAME, CardCategory::DesignResponse, base::IdSpace::PerCardType};
    using Format = DesignRespUserRoutineFormat;

    [[nodiscard]] static base::EntityId cardId(const DesignRespUserRoutineCard& card) noexcept { return card.id; }
    std::uint32_t append(const DesignRespUserRoutineCard& card, base::CardKey key);
    [[nodiscard]] DesignRespUserRoutineCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const DesignRespUserRoutineCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<DesignRespUserRoutineCard> m_cards;
};

} // namespace oor::model
