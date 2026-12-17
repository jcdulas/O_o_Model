#pragma once

#include "oor/model/cards/elements/crackTip2DProp/CrackTip2DPropCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct CrackTip2DPropFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const CrackTip2DPropCard& card);
    [[nodiscard]] static std::optional<CrackTip2DPropCard> read(FieldReader& reader);
    static void write(const CrackTip2DPropCard& card, FieldWriter& writer);
};

// All the CrackTip2DProp properties. The ID is a property ID, in the space every property shares; matId names a
// material.
class CrackTip2DPropTable final : public TypedTable<CrackTip2DPropTable, CrackTip2DPropCard>
{
public:
    static constexpr std::string_view NAME = "CrackTip2DProp";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Property, base::IdSpace::Property};
    using Format = CrackTip2DPropFormat;

    CrackTip2DPropTable()
        : m_planeCondition(CrackTip2DPropCard::DEFAULT_PLANE_CONDITION),
          m_gammaCoefficient(CrackTip2DPropCard::DEFAULT_GAMMA),
          m_phiAngle(CrackTip2DPropCard::DEFAULT_PHI)
    {
    }

    [[nodiscard]] static base::EntityId cardId(const CrackTip2DPropCard& card) noexcept { return card.id; }
    std::uint32_t append(const CrackTip2DPropCard& card, base::CardKey key);
    [[nodiscard]] CrackTip2DPropCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const CrackTip2DPropCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& matIdColumn() noexcept { return m_matId; }
    [[nodiscard]] Column<double>& thicknessColumn() noexcept { return m_thickness; }
    [[nodiscard]] Column<std::int32_t>& planeConditionColumn() noexcept { return m_planeCondition; }
    [[nodiscard]] Column<double>& nonStructMassColumn() noexcept { return m_nonStructMass; }
    [[nodiscard]] Column<double>& gammaCoefficientColumn() noexcept { return m_gammaCoefficient; }
    [[nodiscard]] Column<double>& phiAngleColumn() noexcept { return m_phiAngle; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_matId;
    Column<double> m_thickness;
    Column<std::int32_t> m_planeCondition;
    Column<double> m_nonStructMass;
    Column<double> m_gammaCoefficient;
    Column<double> m_phiAngle;
};

} // namespace oor::model
