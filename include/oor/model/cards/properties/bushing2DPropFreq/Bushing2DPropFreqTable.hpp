#pragma once

#include "oor/model/cards/properties/bushing2DPropFreq/Bushing2DPropFreqCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <array>
#include <optional>
#include <vector>

namespace oor::model
{

struct Bushing2DPropFreqFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const Bushing2DPropFreqCard& card);
    [[nodiscard]] static std::optional<Bushing2DPropFreqCard> read(FieldReader& reader);
    static void write(const Bushing2DPropFreqCard& card, FieldWriter& writer);
};

// All the Bushing2DPropFreq cards. The ID space is the card type's own: the ID is the one of the Bushing2DProp that the
// card extends (one Bushing2DPropFreq per Bushing2DProp), so it is also a reference to a property, as for the
// BushingPropFreq. The three groups of terms are (N, 4) NumPy views without copy; the tables are TableDynamic entries
// (ReferenceTarget::DynamicTable).
class Bushing2DPropFreqTable final : public TypedTable<Bushing2DPropFreqTable, Bushing2DPropFreqCard>
{
public:
    static constexpr std::string_view NAME = "Bushing2DPropFreq";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Property, base::IdSpace::PerCardType};
    using Format = Bushing2DPropFreqFormat;

    [[nodiscard]] static base::EntityId cardId(const Bushing2DPropFreqCard& card) noexcept { return card.id; }
    std::uint32_t append(const Bushing2DPropFreqCard& card, base::CardKey key);
    [[nodiscard]] Bushing2DPropFreqCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const Bushing2DPropFreqCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<std::array<base::EntityId, Bushing2DPropFreqCard::TERM_COUNT>>&
    stiffnessTableIdsColumn() noexcept
    {
        return m_stiffnessTableIds;
    }
    [[nodiscard]] Column<std::array<base::EntityId, Bushing2DPropFreqCard::TERM_COUNT>>&
    dampingTableIdsColumn() noexcept
    {
        return m_dampingTableIds;
    }
    [[nodiscard]] Column<std::array<base::EntityId, Bushing2DPropFreqCard::TERM_COUNT>>& massTableIdsColumn() noexcept
    {
        return m_massTableIds;
    }

private:
    Column<base::EntityId> m_id;
    Column<std::array<base::EntityId, Bushing2DPropFreqCard::TERM_COUNT>> m_stiffnessTableIds;
    Column<std::array<base::EntityId, Bushing2DPropFreqCard::TERM_COUNT>> m_dampingTableIds;
    Column<std::array<base::EntityId, Bushing2DPropFreqCard::TERM_COUNT>> m_massTableIds;
};

} // namespace oor::model
