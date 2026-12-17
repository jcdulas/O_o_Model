#pragma once

#include "oor/model/cards/aero/aeroFiniteBeamSpline/AeroFiniteBeamSplineCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <string_view>
#include <vector>

namespace oor::model
{

struct AeroFiniteBeamSplineFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroFiniteBeamSplineCard& card);
    [[nodiscard]] static std::optional<AeroFiniteBeamSplineCard> read(FieldReader& reader);
    static void write(const AeroFiniteBeamSplineCard& card, FieldWriter& writer);
};

// All the AeroFiniteBeamSpline cards, in the category AeroSpline (the number space of the splines is shared by
// AeroSurfaceSpline, AeroBeamSpline, their BoxList forms, AeroSplineEquation, AeroFiniteSurfaceSpline,
// AeroFiniteBeamSpline and AeroUserSpline; IdSpace::PerCardType refuses a repeat inside this type and a check across
// the types reports the others). The aeroPanelId is an aerodynamic element (ReferenceTarget::AeroElement) and may be
// blank, the aeroBoxListId an AeroBoxList card (ReferenceTarget::AeroList), nodeSetId an IdList or TypedIdList
// (ReferenceTarget::Set) and frameId a coordinate system. The cards are kept whole (CardRows) next to their id: an
// AeroFiniteBeamSpline has a dozen fields of its own and few of them are ever set.
class AeroFiniteBeamSplineTable final : public TypedTable<AeroFiniteBeamSplineTable, AeroFiniteBeamSplineCard>
{
public:
    static constexpr std::string_view NAME = "AeroFiniteBeamSpline";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroSpline, base::IdSpace::PerCardType};
    using Format = AeroFiniteBeamSplineFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroFiniteBeamSplineCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroFiniteBeamSplineCard& card, base::CardKey key);
    [[nodiscard]] AeroFiniteBeamSplineCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const AeroFiniteBeamSplineCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<AeroFiniteBeamSplineCard> m_cards;
};

} // namespace oor::model
