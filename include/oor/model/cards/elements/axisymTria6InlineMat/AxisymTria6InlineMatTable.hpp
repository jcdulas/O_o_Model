#pragma once

#include "oor/model/cards/elements/axisymTria6InlineMat/AxisymTria6InlineMatCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <array>
#include <optional>
#include <vector>

namespace oor::model
{

struct AxisymTria6InlineMatFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AxisymTria6InlineMatCard& card);
    [[nodiscard]] static std::optional<AxisymTria6InlineMatCard> read(FieldReader& reader);
    static void write(const AxisymTria6InlineMatCard& card, FieldWriter& writer);
};

// All the AxisymTria6InlineMat elements: the nodes are one column of six IDs per element, 0 for an absent edge point
// (an (N, 6) NumPy view without copy).
class AxisymTria6InlineMatTable final : public TypedTable<AxisymTria6InlineMatTable, AxisymTria6InlineMatCard>
{
public:
    static constexpr std::string_view NAME = "AxisymTria6InlineMat";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Element, base::IdSpace::Element};
    using Format = AxisymTria6InlineMatFormat;

    [[nodiscard]] static base::EntityId cardId(const AxisymTria6InlineMatCard& card) noexcept { return card.id; }
    std::uint32_t append(const AxisymTria6InlineMatCard& card, base::CardKey key);
    [[nodiscard]] AxisymTria6InlineMatCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const AxisymTria6InlineMatCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& matIdColumn() noexcept { return m_matId; }
    [[nodiscard]] Column<std::array<base::EntityId, AxisymTria6InlineMatCard::NODE_COUNT>>& nodesColumn() noexcept
    {
        return m_nodes;
    }
    [[nodiscard]] Column<double>& thetaInDegreesColumn() noexcept { return m_thetaInDegrees; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_matId;
    Column<std::array<base::EntityId, AxisymTria6InlineMatCard::NODE_COUNT>> m_nodes;
    Column<double> m_thetaInDegrees;
};

} // namespace oor::model
