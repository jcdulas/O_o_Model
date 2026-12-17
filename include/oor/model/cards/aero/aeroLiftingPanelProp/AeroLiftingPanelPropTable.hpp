#pragma once

#include "oor/model/cards/aero/aeroLiftingPanelProp/AeroLiftingPanelPropCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace oor::model
{

struct AeroLiftingPanelPropFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroLiftingPanelPropCard& card);
    [[nodiscard]] static std::optional<AeroLiftingPanelPropCard> read(FieldReader& reader);
    static void write(const AeroLiftingPanelPropCard& card, FieldWriter& writer);
};

// All the AeroLiftingPanelProp cards. The id is in the space the five aerodynamic property cards share
// (IdSpace::AeroProperty, category AeroProperty): an aerodynamic panel or body names it
// (ReferenceTarget::AeroProperty). Each body is the id of an AeroBody (ReferenceTarget::AeroElement: the type of the
// card it names is a rule between cards).
class AeroLiftingPanelPropTable final : public TypedTable<AeroLiftingPanelPropTable, AeroLiftingPanelPropCard>
{
public:
    static constexpr std::string_view NAME = "AeroLiftingPanelProp";
    static inline const CardTypeInfo INFO{NAME, CardCategory::AeroProperty, base::IdSpace::AeroProperty};
    using Format = AeroLiftingPanelPropFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroLiftingPanelPropCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroLiftingPanelPropCard& card, base::CardKey key);
    [[nodiscard]] AeroLiftingPanelPropCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const AeroLiftingPanelPropCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<std::array<base::EntityId, AeroLiftingPanelPropCard::BODY_COUNT>>& bodiesColumn() noexcept
    {
        return m_bodies;
    }

private:
    Column<base::EntityId> m_id;
    Column<std::array<base::EntityId, AeroLiftingPanelPropCard::BODY_COUNT>> m_bodies;
};

} // namespace oor::model
