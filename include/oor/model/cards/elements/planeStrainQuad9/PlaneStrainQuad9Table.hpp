#pragma once

#include "oor/model/cards/elements/planeStrainQuad9/PlaneStrainQuad9Card.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <array>
#include <optional>
#include <vector>

namespace oor::model
{

struct PlaneStrainQuad9Format
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const PlaneStrainQuad9Card& card);
    [[nodiscard]] static std::optional<PlaneStrainQuad9Card> read(FieldReader& reader);
    static void write(const PlaneStrainQuad9Card& card, FieldWriter& writer);
};

// All the PlaneStrainQuad9 elements: the nodes are one column of nine IDs per element, 0 for an absent edge point (an
// (N, 9) NumPy view without copy).
class PlaneStrainQuad9Table final : public TypedTable<PlaneStrainQuad9Table, PlaneStrainQuad9Card>
{
public:
    static constexpr std::string_view NAME = "PlaneStrainQuad9";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Element, base::IdSpace::Element, false,
                                          base::IdClass::Shared, base::IdClass::ShellProperty};
    using Format = PlaneStrainQuad9Format;

    PlaneStrainQuad9Table() : m_matFrameId(PlaneStrainQuad9Card::NO_MAT_FRAME_ID) {}

    [[nodiscard]] static base::EntityId cardId(const PlaneStrainQuad9Card& card) noexcept { return card.id; }
    std::uint32_t append(const PlaneStrainQuad9Card& card, base::CardKey key);
    [[nodiscard]] PlaneStrainQuad9Card card(std::uint32_t row) const;
    void store(std::uint32_t row, const PlaneStrainQuad9Card& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& propIdColumn() noexcept { return m_propId; }
    [[nodiscard]] Column<std::array<base::EntityId, PlaneStrainQuad9Card::NODE_COUNT>>& nodesColumn() noexcept
    {
        return m_nodes;
    }
    [[nodiscard]] Column<double>& thetaInDegreesColumn() noexcept { return m_thetaInDegrees; }
    [[nodiscard]] Column<base::EntityId>& matFrameIdColumn() noexcept { return m_matFrameId; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_propId;
    Column<std::array<base::EntityId, PlaneStrainQuad9Card::NODE_COUNT>> m_nodes;
    Column<double> m_thetaInDegrees;
    Column<base::EntityId> m_matFrameId;
};

} // namespace oor::model
