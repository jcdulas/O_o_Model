#pragma once

#include "oor/model/cards/thermal/heatFluxNodalLoad/HeatFluxNodalLoadCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <array>
#include <optional>
#include <vector>

namespace oor::model
{

struct HeatFluxNodalLoadFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const HeatFluxNodalLoadCard& card);
    [[nodiscard]] static std::optional<HeatFluxNodalLoadCard> read(FieldReader& reader);
    static void write(const HeatFluxNodalLoadCard& card, FieldWriter& writer);
};

// All the HeatFluxNodalLoad cards. The ID is a load set ID shared by many cards (IdSpace::Group, category Load).
class HeatFluxNodalLoadTable final : public TypedTable<HeatFluxNodalLoadTable, HeatFluxNodalLoadCard>
{
public:
    static constexpr std::string_view NAME = "HeatFluxNodalLoad";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Load, base::IdSpace::Group};
    using Format = HeatFluxNodalLoadFormat;

    [[nodiscard]] static base::EntityId cardId(const HeatFluxNodalLoadCard& card) noexcept { return card.id; }
    std::uint32_t append(const HeatFluxNodalLoadCard& card, base::CardKey key);
    [[nodiscard]] HeatFluxNodalLoadCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const HeatFluxNodalLoadCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& elemIdColumn() noexcept { return m_elemId; }
    [[nodiscard]] Column<std::array<double, HeatFluxNodalLoadCard::POINT_COUNT>>& heatFluxColumn() noexcept
    {
        return m_heatFlux;
    }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_elemId;
    Column<std::array<double, HeatFluxNodalLoadCard::POINT_COUNT>> m_heatFlux;
};

} // namespace oor::model
