#pragma once

#include "oor/model/cards/aero/aeroMachBoxProp/AeroMachBoxPropCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct AeroMachBoxPropFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroMachBoxPropCard& card);
    [[nodiscard]] static std::optional<AeroMachBoxPropCard> read(FieldReader& reader);
    static void write(const AeroMachBoxPropCard& card, FieldWriter& writer);
};

// All the AeroMachBoxProp cards, kept whole next to a column of their PIDs. The id is in the space the five
// aerodynamic property cards share (IdSpace::AeroProperty, category AeroProperty): an AeroMachBoxPanel names it
// (ReferenceTarget::AeroProperty). The card names no other card.
class AeroMachBoxPropTable final : public TypedTable<AeroMachBoxPropTable, AeroMachBoxPropCard>
{
public:
    static constexpr std::string_view NAME = "AeroMachBoxProp";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroProperty, base::IdSpace::AeroProperty};
    using Format = AeroMachBoxPropFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroMachBoxPropCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroMachBoxPropCard& card, base::CardKey key);
    [[nodiscard]] AeroMachBoxPropCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const AeroMachBoxPropCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<AeroMachBoxPropCard> m_cards;
};

} // namespace oor::model
