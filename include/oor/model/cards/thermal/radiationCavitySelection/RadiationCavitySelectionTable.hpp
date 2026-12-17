#pragma once

#include "oor/model/cards/thermal/radiationCavitySelection/RadiationCavitySelectionCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/VariableLengthColumn.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct RadiationCavitySelectionFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const RadiationCavitySelectionCard& card);
    [[nodiscard]] static std::optional<RadiationCavitySelectionCard> read(FieldReader& reader);
    static void write(const RadiationCavitySelectionCard& card, FieldWriter& writer);
};

// All the RadiationCavitySelection cards. A RadiationCavitySelection has no ID (IdSpace::None: the cards are one list
// of cavities between them); its cavities are references to the cards of the radiation cavities.
class RadiationCavitySelectionTable final
    : public TypedTable<RadiationCavitySelectionTable, RadiationCavitySelectionCard>
{
public:
    static constexpr std::string_view NAME = "RadiationCavitySelection";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Other, base::IdSpace::None};
    using Format = RadiationCavitySelectionFormat;

    [[nodiscard]] static base::EntityId cardId(const RadiationCavitySelectionCard&) noexcept { return 0; }
    std::uint32_t append(const RadiationCavitySelectionCard& card, base::CardKey key);
    [[nodiscard]] RadiationCavitySelectionCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const RadiationCavitySelectionCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t) const { return 0; }
    void setIdAtRow(std::uint32_t, base::EntityId) {}
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] VariableLengthColumn<base::EntityId>& cavitiesColumn() noexcept { return m_cavities; }

private:
    VariableLengthColumn<base::EntityId> m_cavities;
};

} // namespace oor::model
