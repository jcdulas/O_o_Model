#pragma once

#include "oor/model/cards/aero/aeroPistonPanel/AeroPistonPanelCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct AeroPistonPanelFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroPistonPanelCard& card);
    [[nodiscard]] static std::optional<AeroPistonPanelCard> read(FieldReader& reader);
    static void write(const AeroPistonPanelCard& card, FieldWriter& writer);
};

// All the AeroPistonPanel cards, kept whole next to a column of their EIDs. The id is in the space of the aerodynamic
// elements (IdSpace::AeroElement, category AeroElement) that AeroLiftingPanel, AeroBody, AeroMachBoxPanel,
// AeroStripPanel, AeroPistonPanel share. The propId is an AeroPistonProp (ReferenceTarget::AeroProperty),
// positionFrameId a coordinate system, spanDivisionListId and thicknessIntegralListId AeroFactorList cards
// (ReferenceTarget::AeroFactor).
class AeroPistonPanelTable final : public TypedTable<AeroPistonPanelTable, AeroPistonPanelCard>
{
public:
    static constexpr std::string_view NAME = "AeroPistonPanel";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroElement, base::IdSpace::AeroElement};
    using Format = AeroPistonPanelFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroPistonPanelCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroPistonPanelCard& card, base::CardKey key);
    [[nodiscard]] AeroPistonPanelCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const AeroPistonPanelCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<AeroPistonPanelCard> m_cards;
};

} // namespace oor::model
