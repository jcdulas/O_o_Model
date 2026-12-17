#pragma once

#include "oor/model/cards/aero/aeroBeamSpline/AeroBeamSplineCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace oor::model
{

struct AeroBeamSplineFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroBeamSplineCard& card);
    [[nodiscard]] static std::optional<AeroBeamSplineCard> read(FieldReader& reader);
    static void write(const AeroBeamSplineCard& card, FieldWriter& writer);
};

// All the AeroBeamSpline cards, in the category AeroSpline (the number space of the splines is shared by
// AeroSurfaceSpline, AeroBeamSpline, their BoxList forms, AeroSplineEquation, AeroFiniteSurfaceSpline,
// AeroFiniteBeamSpline and AeroUserSpline; IdSpace::PerCardType refuses a repeat inside this type and a check across
// the types reports the others). The aeroPanelId is an aerodynamic element (ReferenceTarget::AeroElement), firstBox and
// lastBox aerodynamic boxes (ReferenceTarget::AeroBox), nodeSetId an IdList or TypedIdList (ReferenceTarget::Set) and
// frameId a coordinate system.
class AeroBeamSplineTable final : public TypedTable<AeroBeamSplineTable, AeroBeamSplineCard>
{
public:
    static constexpr std::string_view NAME = "AeroBeamSpline";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroSpline, base::IdSpace::PerCardType};
    using Format = AeroBeamSplineFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroBeamSplineCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroBeamSplineCard& card, base::CardKey key);
    [[nodiscard]] AeroBeamSplineCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const AeroBeamSplineCard& card);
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
    [[nodiscard]] Column<double>& bendingTorsionRatioColumn() noexcept { return m_bendingTorsionRatio; }
    [[nodiscard]] Column<base::EntityId>& frameIdColumn() noexcept { return m_frameId; }
    [[nodiscard]] Column<double>& rotationFlexibilityXColumn() noexcept { return m_rotationFlexibilityX; }
    [[nodiscard]] Column<double>& rotationFlexibilityYColumn() noexcept { return m_rotationFlexibilityY; }
    [[nodiscard]] Column<std::uint8_t>& usageColumn() noexcept { return m_usage; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_aeroPanelId;
    Column<base::EntityId> m_firstBox;
    Column<base::EntityId> m_lastBox;
    Column<base::EntityId> m_nodeSetId;
    Column<double> m_linearFlexibility;
    Column<double> m_bendingTorsionRatio{1.0};
    Column<base::EntityId> m_frameId;
    Column<double> m_rotationFlexibilityX;
    Column<double> m_rotationFlexibilityY;
    Column<std::uint8_t> m_usage{static_cast<std::uint8_t>(SplineUsage::Both)};
};

} // namespace oor::model
