#pragma once

#include "oor/model/cards/aero/aeroPistonProp/AeroPistonPropCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct AeroPistonPropFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroPistonPropCard& card);
    [[nodiscard]] static std::optional<AeroPistonPropCard> read(FieldReader& reader);
    static void write(const AeroPistonPropCard& card, FieldWriter& writer);
};

// All the AeroPistonProp cards. The id is in the space of the aerodynamic properties (IdSpace::AeroProperty, category
// AeroProperty), which AeroLiftingPanelProp, AeroBodyProp, AeroMachBoxProp, AeroStripProp, AeroPistonProp share: an
// AeroPistonPanel names it (ReferenceTarget::AeroProperty). angleOfAttackListId, chordCoordListId and
// thicknessRatioListId are AeroFactorList cards (ReferenceTarget::AeroFactor). The card is kept whole: the strips are a
// list that nobody reads as a column.
class AeroPistonPropTable final : public TypedTable<AeroPistonPropTable, AeroPistonPropCard>
{
public:
    static constexpr std::string_view NAME = "AeroPistonProp";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroProperty, base::IdSpace::AeroProperty};
    using Format = AeroPistonPropFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroPistonPropCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroPistonPropCard& card, base::CardKey key);
    [[nodiscard]] AeroPistonPropCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const AeroPistonPropCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<AeroPistonPropCard> m_cards;
};

} // namespace oor::model
