#pragma once

#include "oor/model/cards/properties/bushingProp/BushingPropCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <array>
#include <optional>
#include <vector>

namespace oor::model
{

struct BushingPropFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const BushingPropCard& card);
    [[nodiscard]] static std::optional<BushingPropCard> read(FieldReader& reader);
    static void write(const BushingPropCard& card, FieldWriter& writer);
};

// All the BushingProp cards. The stiffness, damping and structural damping are (N, 6) NumPy views, the recovery
// coefficients (stressFactorTranslational, stressFactorRotational, strainFactorTranslational, strainFactorRotational)
// an (N, 4) view and (alphaCoefficient, referenceTemperature, coincidentLength) an (N, 3) view.
class BushingPropTable final : public TypedTable<BushingPropTable, BushingPropCard>
{
public:
    static constexpr std::string_view NAME = "BushingProp";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Property, base::IdSpace::Property, false,
                                          base::IdClass::BushProperty};
    using Format = BushingPropFormat;

    BushingPropTable() : m_recovery({1.0, 1.0, 1.0, 1.0}) {}

    [[nodiscard]] static base::EntityId cardId(const BushingPropCard& card) noexcept { return card.id; }
    std::uint32_t append(const BushingPropCard& card, base::CardKey key);
    [[nodiscard]] BushingPropCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const BushingPropCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<std::array<double, 6>>& stiffnessColumn() noexcept { return m_stiffness; }
    [[nodiscard]] Column<std::array<double, 6>>& dampingColumn() noexcept { return m_damping; }
    [[nodiscard]] Column<std::array<double, 6>>& structuralDampingColumn() noexcept { return m_structuralDamping; }
    [[nodiscard]] Column<std::array<double, 4>>& recoveryColumn() noexcept
    {
        return m_recovery;
    } // stressFactorTranslational stressFactorRotational strainFactorTranslational strainFactorRotational
    [[nodiscard]] Column<double>& massColumn() noexcept { return m_mass; }
    [[nodiscard]] Column<std::array<double, 3>>& thermalColumn() noexcept
    {
        return m_thermal;
    } // alphaCoefficient referenceTemperature coincidentLength

private:
    Column<base::EntityId> m_id;
    Column<std::array<double, 6>> m_stiffness;
    Column<std::array<double, 6>> m_damping;
    Column<std::array<double, 6>> m_structuralDamping;
    Column<std::array<double, 4>> m_recovery;
    Column<double> m_mass;
    Column<std::array<double, 3>> m_thermal;
};

} // namespace oor::model
