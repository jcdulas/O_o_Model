#pragma once

#include "oor/model/cards/rigid_elements/rigidBarFromA/RigidBarFromACard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace oor::model
{

struct RigidBarFromAFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const RigidBarFromACard& card);
    [[nodiscard]] static std::optional<RigidBarFromACard> read(FieldReader& reader);
    static void write(const RigidBarFromACard& card, FieldWriter& writer);
};

// All the RigidBarFromA cards. A rigid element is an element: its ID is unique among the rigid elements.
class RigidBarFromATable final : public TypedTable<RigidBarFromATable, RigidBarFromACard>
{
public:
    static constexpr std::string_view NAME = "RigidBarFromA";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Element, base::IdSpace::Element, false,
                                          base::IdClass::RigidElement};
    using Format = RigidBarFromAFormat;

    [[nodiscard]] static base::EntityId cardId(const RigidBarFromACard& card) noexcept { return card.id; }
    std::uint32_t append(const RigidBarFromACard& card, base::CardKey key);
    [[nodiscard]] RigidBarFromACard card(std::uint32_t row) const;
    void store(std::uint32_t row, const RigidBarFromACard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& nodeAColumn() noexcept { return m_nodeA; }
    [[nodiscard]] Column<base::EntityId>& nodeBColumn() noexcept { return m_nodeB; }
    [[nodiscard]] Column<std::int32_t>& componentsBColumn() noexcept { return m_componentsB; }
    [[nodiscard]] Column<double>& alphaCoefficientColumn() noexcept { return m_alphaCoefficient; }
    [[nodiscard]] Column<double>& referenceTemperatureColumn() noexcept { return m_referenceTemperature; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_nodeA;
    Column<base::EntityId> m_nodeB;
    Column<std::int32_t> m_componentsB{123456};
    Column<double> m_alphaCoefficient;
    Column<double> m_referenceTemperature;
};

} // namespace oor::model
