#pragma once

#include "oor/model/cards/elements/crackTip3DProp/CrackTip3DPropCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct CrackTip3DPropFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const CrackTip3DPropCard& card);
    [[nodiscard]] static std::optional<CrackTip3DPropCard> read(FieldReader& reader);
    static void write(const CrackTip3DPropCard& card, FieldWriter& writer);
};

// All the CrackTip3DProp properties. The ID is a property ID, in the space every property shares; matId names a
// material.
class CrackTip3DPropTable final : public TypedTable<CrackTip3DPropTable, CrackTip3DPropCard>
{
public:
    static constexpr std::string_view NAME = "CrackTip3DProp";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Property, base::IdSpace::Property};
    using Format = CrackTip3DPropFormat;

    CrackTip3DPropTable()
        : m_gammaCoefficient(CrackTip3DPropCard::DEFAULT_GAMMA), m_phiAngle(CrackTip3DPropCard::DEFAULT_PHI)
    {
    }

    [[nodiscard]] static base::EntityId cardId(const CrackTip3DPropCard& card) noexcept { return card.id; }
    std::uint32_t append(const CrackTip3DPropCard& card, base::CardKey key);
    [[nodiscard]] CrackTip3DPropCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const CrackTip3DPropCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& matIdColumn() noexcept { return m_matId; }
    [[nodiscard]] Column<double>& gammaCoefficientColumn() noexcept { return m_gammaCoefficient; }
    [[nodiscard]] Column<double>& phiAngleColumn() noexcept { return m_phiAngle; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_matId;
    Column<double> m_gammaCoefficient;
    Column<double> m_phiAngle;
};

} // namespace oor::model
