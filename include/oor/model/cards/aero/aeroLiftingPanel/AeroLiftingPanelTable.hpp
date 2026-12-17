#pragma once

#include "oor/model/cards/aero/aeroLiftingPanel/AeroLiftingPanelCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace oor::model
{

struct AeroLiftingPanelFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroLiftingPanelCard& card);
    [[nodiscard]] static std::optional<AeroLiftingPanelCard> read(FieldReader& reader);
    static void write(const AeroLiftingPanelCard& card, FieldWriter& writer);
};

// All the AeroLiftingPanel cards. The id is in the space of the aerodynamic elements (IdSpace::AeroElement, category
// AeroElement), which AeroLiftingPanel shares with AeroBody to AeroPistonPanel and not with the structural elements: a
// spline names it (ReferenceTarget::AeroElement) and the boxes it takes from the id on are ReferenceTarget::AeroBox.
// The propId is an AeroLiftingPanelProp (ReferenceTarget::AeroProperty), positionFrameId a coordinate system,
// spanDivisionListId and chordDivisionListId AeroFactorList cards (ReferenceTarget::AeroFactor).
class AeroLiftingPanelTable final : public TypedTable<AeroLiftingPanelTable, AeroLiftingPanelCard>
{
public:
    static constexpr std::string_view NAME = "AeroLiftingPanel";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroElement, base::IdSpace::AeroElement};
    using Format = AeroLiftingPanelFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroLiftingPanelCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroLiftingPanelCard& card, base::CardKey key);
    [[nodiscard]] AeroLiftingPanelCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const AeroLiftingPanelCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& propIdColumn() noexcept { return m_propId; }
    [[nodiscard]] Column<base::EntityId>& positionFrameIdColumn() noexcept { return m_positionFrameId; }
    [[nodiscard]] Column<std::int32_t>& spanBoxCountColumn() noexcept { return m_spanBoxCount; }
    [[nodiscard]] Column<std::int32_t>& chordBoxCountColumn() noexcept { return m_chordBoxCount; }
    [[nodiscard]] Column<base::EntityId>& spanDivisionListIdColumn() noexcept { return m_spanDivisionListId; }
    [[nodiscard]] Column<base::EntityId>& chordDivisionListIdColumn() noexcept { return m_chordDivisionListId; }
    [[nodiscard]] Column<base::EntityId>& interferenceGroupIdColumn() noexcept { return m_interferenceGroupId; }
    [[nodiscard]] Column<std::array<double, 3>>& point1Column() noexcept { return m_point1; }
    [[nodiscard]] Column<double>& rootChordColumn() noexcept { return m_rootChord; }
    [[nodiscard]] Column<std::array<double, 3>>& point4Column() noexcept { return m_point4; }
    [[nodiscard]] Column<double>& tipChordColumn() noexcept { return m_tipChord; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_propId;
    Column<base::EntityId> m_positionFrameId;
    Column<std::int32_t> m_spanBoxCount;
    Column<std::int32_t> m_chordBoxCount;
    Column<base::EntityId> m_spanDivisionListId;
    Column<base::EntityId> m_chordDivisionListId;
    Column<base::EntityId> m_interferenceGroupId;
    Column<std::array<double, 3>> m_point1;
    Column<double> m_rootChord;
    Column<std::array<double, 3>> m_point4;
    Column<double> m_tipChord;
};

} // namespace oor::model
