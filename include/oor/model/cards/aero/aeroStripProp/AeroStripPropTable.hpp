#pragma once

#include "oor/model/cards/aero/aeroStripProp/AeroStripPropCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct AeroStripPropFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroStripPropCard& card);
    [[nodiscard]] static std::optional<AeroStripPropCard> read(FieldReader& reader);
    static void write(const AeroStripPropCard& card, FieldWriter& writer);
};

// All the AeroStripProp cards. The id is in the space of the aerodynamic properties (IdSpace::AeroProperty, category
// AeroProperty), which AeroLiftingPanelProp, AeroBodyProp, AeroMachBoxProp, AeroStripProp, AeroPistonProp share: an
// AeroStripPanel names it (ReferenceTarget::AeroProperty). liftSlopeListId and circulationListId are AeroFactorList
// cards (ReferenceTarget::AeroFactor). The card is kept whole: the strips are a list of triples that nobody reads as
// columns.
class AeroStripPropTable final : public TypedTable<AeroStripPropTable, AeroStripPropCard>
{
public:
    static constexpr std::string_view NAME = "AeroStripProp";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroProperty, base::IdSpace::AeroProperty};
    using Format = AeroStripPropFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroStripPropCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroStripPropCard& card, base::CardKey key);
    [[nodiscard]] AeroStripPropCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const AeroStripPropCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<AeroStripPropCard> m_cards;
};

} // namespace oor::model
