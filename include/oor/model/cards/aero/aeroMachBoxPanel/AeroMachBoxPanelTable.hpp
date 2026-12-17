#pragma once

#include "oor/model/cards/aero/aeroMachBoxPanel/AeroMachBoxPanelCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct AeroMachBoxPanelFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroMachBoxPanelCard& card);
    [[nodiscard]] static std::optional<AeroMachBoxPanelCard> read(FieldReader& reader);
    static void write(const AeroMachBoxPanelCard& card, FieldWriter& writer);
};

// All the AeroMachBoxPanel cards, kept whole next to a column of their EIDs. The id is in the space of the aerodynamic
// elements (IdSpace::AeroElement, category AeroElement) that AeroLiftingPanel, AeroBody, AeroMachBoxPanel,
// AeroStripPanel, AeroPistonPanel share. The propId is an AeroMachBoxProp (ReferenceTarget::AeroProperty),
// positionFrameId a coordinate system, wingPointListId, controlPointListId1 and controlPointListId2 AeroFactorList
// cards (ReferenceTarget::AeroFactor).
class AeroMachBoxPanelTable final : public TypedTable<AeroMachBoxPanelTable, AeroMachBoxPanelCard>
{
public:
    static constexpr std::string_view NAME = "AeroMachBoxPanel";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroElement, base::IdSpace::AeroElement};
    using Format = AeroMachBoxPanelFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroMachBoxPanelCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroMachBoxPanelCard& card, base::CardKey key);
    [[nodiscard]] AeroMachBoxPanelCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const AeroMachBoxPanelCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<AeroMachBoxPanelCard> m_cards;
};

} // namespace oor::model
