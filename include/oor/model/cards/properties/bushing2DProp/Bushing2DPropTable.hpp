#pragma once

#include "oor/model/cards/properties/bushing2DProp/Bushing2DPropCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct Bushing2DPropFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const Bushing2DPropCard& card);
    [[nodiscard]] static std::optional<Bushing2DPropCard> read(FieldReader& reader);
    static void write(const Bushing2DPropCard& card, FieldWriter& writer);
};

// All the Bushing2DProp properties, each kept whole (the nominal values and, at most, one of the two options): the ID
// is in the space every property type shares (IdSpace::Property), so the id of a Bushing2D finds it. A Bushing2DProp
// names no other card.
class Bushing2DPropTable final : public TypedTable<Bushing2DPropTable, Bushing2DPropCard>
{
public:
    static constexpr std::string_view NAME = "Bushing2DProp";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Property, base::IdSpace::Property};
    using Format = Bushing2DPropFormat;

    [[nodiscard]] static base::EntityId cardId(const Bushing2DPropCard& card) noexcept { return card.id; }
    std::uint32_t append(const Bushing2DPropCard& card, base::CardKey key);
    [[nodiscard]] Bushing2DPropCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const Bushing2DPropCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t, ReferenceVisitor&) override {} // a Bushing2DProp refers to no other card

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<Bushing2DPropCard> m_cards;
};

} // namespace oor::model
