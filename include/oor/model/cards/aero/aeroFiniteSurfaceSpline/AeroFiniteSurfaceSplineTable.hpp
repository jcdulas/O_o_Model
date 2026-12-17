#pragma once

#include "oor/model/cards/aero/aeroFiniteSurfaceSpline/AeroFiniteSurfaceSplineCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <string_view>
#include <vector>

namespace oor::model
{

struct AeroFiniteSurfaceSplineFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroFiniteSurfaceSplineCard& card);
    [[nodiscard]] static std::optional<AeroFiniteSurfaceSplineCard> read(FieldReader& reader);
    static void write(const AeroFiniteSurfaceSplineCard& card, FieldWriter& writer);
};

// All the AeroFiniteSurfaceSpline cards, in the category AeroSpline (the number space of the splines is shared by
// AeroSurfaceSpline, AeroBeamSpline, their BoxList forms, AeroSplineEquation, AeroFiniteSurfaceSpline,
// AeroFiniteBeamSpline and AeroUserSpline; IdSpace::PerCardType refuses a repeat inside this type and a check across
// the types reports the others). The aeroPanelId is an aerodynamic element (ReferenceTarget::AeroElement) and may be
// blank, the aeroBoxListId and the surfaceElemListId AeroBoxList cards (ReferenceTarget::AeroList) and nodeSetId an
// IdList or TypedIdList (ReferenceTarget::Set). The cards are kept whole (CardRows) next to their id: an
// AeroFiniteSurfaceSpline has nineteen fields of its own and few of them are ever set.
class AeroFiniteSurfaceSplineTable final : public TypedTable<AeroFiniteSurfaceSplineTable, AeroFiniteSurfaceSplineCard>
{
public:
    static constexpr std::string_view NAME = "AeroFiniteSurfaceSpline";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroSpline, base::IdSpace::PerCardType};
    using Format = AeroFiniteSurfaceSplineFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroFiniteSurfaceSplineCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroFiniteSurfaceSplineCard& card, base::CardKey key);
    [[nodiscard]] AeroFiniteSurfaceSplineCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const AeroFiniteSurfaceSplineCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<AeroFiniteSurfaceSplineCard> m_cards;
};

} // namespace oor::model
