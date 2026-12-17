#pragma once

#include "oor/model/cards/properties/heatCapacityProp/HeatCapacityPropCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct HeatCapacityPropFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const HeatCapacityPropCard& card);
    [[nodiscard]] static std::optional<HeatCapacityPropCard> read(FieldReader& reader);
    static void write(const HeatCapacityPropCard& card, FieldWriter& writer);
};

class HeatCapacityPropTable final : public TypedTable<HeatCapacityPropTable, HeatCapacityPropCard>
{
public:
    static constexpr std::string_view NAME = "HeatCapacityProp";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Property, base::IdSpace::Property, false,
                                          base::IdClass::DamperProperty};
    using Format = HeatCapacityPropFormat;

    [[nodiscard]] static base::EntityId cardId(const HeatCapacityPropCard& card) noexcept { return card.id; }
    std::uint32_t append(const HeatCapacityPropCard& card, base::CardKey key);
    [[nodiscard]] HeatCapacityPropCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const HeatCapacityPropCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& matIdColumn() noexcept { return m_matId; }
    [[nodiscard]] Column<double>& heatCapacityColumn() noexcept { return m_heatCapacity; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_matId;
    Column<double> m_heatCapacity;
};

} // namespace oor::model
