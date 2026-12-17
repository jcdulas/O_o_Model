#pragma once

#include "oor/model/cards/aero/aeroSurfaceSpline/AeroSurfaceSplineCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace oor::model
{

struct AeroSurfaceSplineFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroSurfaceSplineCard& card);
    [[nodiscard]] static std::optional<AeroSurfaceSplineCard> read(FieldReader& reader);
    static void write(const AeroSurfaceSplineCard& card, FieldWriter& writer);
};

// All the AeroSurfaceSpline cards, in the category AeroSpline. The id is in the number space of the splines, which the
// cards AeroSurfaceSpline, AeroBeamSpline, their BoxList forms, AeroSplineEquation, AeroFiniteSurfaceSpline,
// AeroFiniteBeamSpline and AeroUserSpline share; each type refuses a repeat of its own (IdSpace::PerCardType) and a
// check across the types reports the others. Nothing names a spline, so no card points here. The aerodynamic panel or
// body is an aerodynamic element (ReferenceTarget::AeroElement), firstBox and lastBox aerodynamic boxes
// (ReferenceTarget::AeroBox) and nodeSetId an IdList or TypedIdList (ReferenceTarget::Set). The method and the usage
// are kept as the numbers of their enumerators.
class AeroSurfaceSplineTable final : public TypedTable<AeroSurfaceSplineTable, AeroSurfaceSplineCard>
{
public:
    static constexpr std::string_view NAME = "AeroSurfaceSpline";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroSpline, base::IdSpace::PerCardType};
    using Format = AeroSurfaceSplineFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroSurfaceSplineCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroSurfaceSplineCard& card, base::CardKey key);
    [[nodiscard]] AeroSurfaceSplineCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const AeroSurfaceSplineCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& aeroPanelIdColumn() noexcept { return m_aeroPanelId; }
    [[nodiscard]] Column<base::EntityId>& firstBoxColumn() noexcept { return m_firstBox; }
    [[nodiscard]] Column<base::EntityId>& lastBoxColumn() noexcept { return m_lastBox; }
    [[nodiscard]] Column<base::EntityId>& nodeSetIdColumn() noexcept { return m_nodeSetId; }
    [[nodiscard]] Column<double>& linearFlexibilityColumn() noexcept { return m_linearFlexibility; }
    [[nodiscard]] Column<std::uint8_t>& methodColumn() noexcept { return m_method; }
    [[nodiscard]] Column<std::uint8_t>& usageColumn() noexcept { return m_usage; }
    [[nodiscard]] Column<std::int32_t>& elemCountXColumn() noexcept { return m_elemCountX; }
    [[nodiscard]] Column<std::int32_t>& elemCountYColumn() noexcept { return m_elemCountY; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_aeroPanelId;
    Column<base::EntityId> m_firstBox;
    Column<base::EntityId> m_lastBox;
    Column<base::EntityId> m_nodeSetId;
    Column<double> m_linearFlexibility;
    Column<std::uint8_t> m_method{static_cast<std::uint8_t>(AeroSurfaceSplineMethod::InfinitePlate)};
    Column<std::uint8_t> m_usage{static_cast<std::uint8_t>(SplineUsage::Both)};
    Column<std::int32_t> m_elemCountX{AeroSurfaceSplineCard::DEFAULT_ELEMENTS};
    Column<std::int32_t> m_elemCountY{AeroSurfaceSplineCard::DEFAULT_ELEMENTS};
};

} // namespace oor::model
