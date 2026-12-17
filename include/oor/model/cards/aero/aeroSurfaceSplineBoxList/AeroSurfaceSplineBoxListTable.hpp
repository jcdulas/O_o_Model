#pragma once

#include "oor/model/cards/aero/aeroSurfaceSplineBoxList/AeroSurfaceSplineBoxListCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <cstdint>
#include <limits>
#include <optional>
#include <string_view>
#include <vector>

namespace oor::model
{

struct AeroSurfaceSplineBoxListFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroSurfaceSplineBoxListCard& card);
    [[nodiscard]] static std::optional<AeroSurfaceSplineBoxListCard> read(FieldReader& reader);
    static void write(const AeroSurfaceSplineBoxListCard& card, FieldWriter& writer);
};

// All the AeroSurfaceSplineBoxList cards, in the category AeroSpline (the number space of the splines is shared by
// AeroSurfaceSpline, AeroBeamSpline, their BoxList forms, AeroSplineEquation, AeroFiniteSurfaceSpline,
// AeroFiniteBeamSpline and AeroUserSpline; IdSpace::PerCardType refuses a repeat inside this type and a check across
// the types reports the others). The aeroPanelId is a panel or a mesh component
// (ReferenceTarget::AeroPanelOrComponent), the aeroBoxListId an AeroBoxList card (ReferenceTarget::AeroList) and
// nodeSetId an IdList or TypedIdList (ReferenceTarget::Set). A blank coreRadius is a NaN in its column.
class AeroSurfaceSplineBoxListTable final
    : public TypedTable<AeroSurfaceSplineBoxListTable, AeroSurfaceSplineBoxListCard>
{
public:
    static constexpr std::string_view NAME = "AeroSurfaceSplineBoxList";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroSpline, base::IdSpace::PerCardType};
    using Format = AeroSurfaceSplineBoxListFormat;
    static constexpr double BLANK = std::numeric_limits<double>::quiet_NaN();

    [[nodiscard]] static base::EntityId cardId(const AeroSurfaceSplineBoxListCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroSurfaceSplineBoxListCard& card, base::CardKey key);
    [[nodiscard]] AeroSurfaceSplineBoxListCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const AeroSurfaceSplineBoxListCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& aeroPanelIdColumn() noexcept { return m_aeroPanelId; }
    [[nodiscard]] Column<base::EntityId>& aeroBoxListIdColumn() noexcept { return m_aeroBoxListId; }
    [[nodiscard]] Column<base::EntityId>& nodeSetIdColumn() noexcept { return m_nodeSetId; }
    [[nodiscard]] Column<double>& linearFlexibilityColumn() noexcept { return m_linearFlexibility; }
    [[nodiscard]] Column<std::uint8_t>& methodColumn() noexcept { return m_method; }
    [[nodiscard]] Column<std::uint8_t>& usageColumn() noexcept { return m_usage; }
    [[nodiscard]] Column<std::int32_t>& elemCountXColumn() noexcept { return m_elemCountX; }
    [[nodiscard]] Column<std::int32_t>& elemCountYColumn() noexcept { return m_elemCountY; }
    [[nodiscard]] Column<std::uint8_t>& functionKindColumn() noexcept { return m_functionKind; }
    [[nodiscard]] Column<double>& coreRadiusColumn() noexcept { return m_coreRadius; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_aeroPanelId;
    Column<base::EntityId> m_aeroBoxListId;
    Column<base::EntityId> m_nodeSetId;
    Column<double> m_linearFlexibility;
    Column<std::uint8_t> m_method{static_cast<std::uint8_t>(AeroSurfaceSplineBoxListMethod::InfinitePlate)};
    Column<std::uint8_t> m_usage{static_cast<std::uint8_t>(SplineUsage::Both)};
    Column<std::int32_t> m_elemCountX{AeroSurfaceSplineBoxListCard::DEFAULT_ELEMENTS};
    Column<std::int32_t> m_elemCountY{AeroSurfaceSplineBoxListCard::DEFAULT_ELEMENTS};
    Column<std::uint8_t> m_functionKind{static_cast<std::uint8_t>(SplineRadialFunction::Wendland2)};
    Column<double> m_coreRadius{BLANK};
};

} // namespace oor::model
