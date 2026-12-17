#pragma once

#include "oor/model/cards/thermal/heatFluxUniformLoad/HeatFluxUniformLoadCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"
#include "oor/model/storage/VariableLengthColumn.hpp"

#include <array>
#include <optional>
#include <vector>

namespace oor::model
{

struct HeatFluxUniformLoadFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const HeatFluxUniformLoadCard& card);
    [[nodiscard]] static std::optional<HeatFluxUniformLoadCard> read(FieldReader& reader);
    static void write(const HeatFluxUniformLoadCard& card, FieldWriter& writer);
};

// All the HeatFluxUniformLoad cards. The ID is a load set ID shared by many cards (IdSpace::Group, category Load). The
// element lists are one CSR column of (first, last, by) runs.
class HeatFluxUniformLoadTable final : public TypedTable<HeatFluxUniformLoadTable, HeatFluxUniformLoadCard>
{
public:
    static constexpr std::string_view NAME = "HeatFluxUniformLoad";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Load, base::IdSpace::Group};
    using Format = HeatFluxUniformLoadFormat;

    [[nodiscard]] static base::EntityId cardId(const HeatFluxUniformLoadCard& card) noexcept { return card.id; }
    std::uint32_t append(const HeatFluxUniformLoadCard& card, base::CardKey key);
    [[nodiscard]] HeatFluxUniformLoadCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const HeatFluxUniformLoadCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<double>& heatFluxColumn() noexcept { return m_heatFlux; }
    [[nodiscard]] VariableLengthColumn<std::array<base::EntityId, 3>>& runsColumn() noexcept { return m_runs; }

private:
    Column<base::EntityId> m_id;
    Column<double> m_heatFlux;
    VariableLengthColumn<std::array<base::EntityId, 3>> m_runs;
};

} // namespace oor::model
