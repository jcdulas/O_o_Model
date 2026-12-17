#pragma once

#include "oor/model/cards/aero/aeroStripPanel/AeroStripPanelCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct AeroStripPanelFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroStripPanelCard& card);
    [[nodiscard]] static std::optional<AeroStripPanelCard> read(FieldReader& reader);
    static void write(const AeroStripPanelCard& card, FieldWriter& writer);
};

// All the AeroStripPanel cards, kept whole next to a column of their EIDs. The id is in the space of the aerodynamic
// elements (IdSpace::AeroElement, category AeroElement) that AeroLiftingPanel, AeroBody, AeroMachBoxPanel,
// AeroStripPanel, AeroPistonPanel share. The propId is an AeroStripProp (ReferenceTarget::AeroProperty),
// positionFrameId a coordinate system, spanDivisionListId an AeroFactorList (ReferenceTarget::AeroFactor).
class AeroStripPanelTable final : public TypedTable<AeroStripPanelTable, AeroStripPanelCard>
{
public:
    static constexpr std::string_view NAME = "AeroStripPanel";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroElement, base::IdSpace::AeroElement};
    using Format = AeroStripPanelFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroStripPanelCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroStripPanelCard& card, base::CardKey key);
    [[nodiscard]] AeroStripPanelCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const AeroStripPanelCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<AeroStripPanelCard> m_cards;
};

} // namespace oor::model
