#pragma once

#include "oor/model/cards/aero/aeroSplineEquation/AeroSplineEquationCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <string_view>
#include <vector>

namespace oor::model
{

struct AeroSplineEquationFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroSplineEquationCard& card);
    [[nodiscard]] static std::optional<AeroSplineEquationCard> read(FieldReader& reader);
    static void write(const AeroSplineEquationCard& card, FieldWriter& writer);
};

// All the AeroSplineEquation cards, in the category AeroSpline (the number space of the splines is shared by
// AeroSurfaceSpline, AeroBeamSpline, their BoxList forms, AeroSplineEquation, AeroFiniteSurfaceSpline,
// AeroFiniteBeamSpline and AeroUserSpline; IdSpace::PerCardType refuses a repeat inside this type and a check across
// the types reports the others). The aeroPanelId is an aerodynamic element (ReferenceTarget::AeroElement), the boxId an
// aerodynamic box (ReferenceTarget::AeroBox) and each nodes a grid point or scalar point
// (ReferenceTarget::ScalarOrGridPoint). The cards are kept whole (CardRows) next to their id: an AeroSplineEquation has
// a handful of points.
class AeroSplineEquationTable final : public TypedTable<AeroSplineEquationTable, AeroSplineEquationCard>
{
public:
    static constexpr std::string_view NAME = "AeroSplineEquation";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroSpline, base::IdSpace::PerCardType};
    using Format = AeroSplineEquationFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroSplineEquationCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroSplineEquationCard& card, base::CardKey key);
    [[nodiscard]] AeroSplineEquationCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const AeroSplineEquationCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<AeroSplineEquationCard> m_cards;
};

} // namespace oor::model
