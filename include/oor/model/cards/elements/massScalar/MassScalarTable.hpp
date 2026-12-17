#pragma once

#include "oor/model/cards/elements/massScalar/MassScalarCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct MassScalarFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const MassScalarCard& card);
    [[nodiscard]] static std::optional<MassScalarCard> read(FieldReader& reader);
    static void write(const MassScalarCard& card, FieldWriter& writer);
};

// All the MassScalar elements.
class MassScalarTable final : public TypedTable<MassScalarTable, MassScalarCard>
{
public:
    static constexpr std::string_view NAME = "MassScalar";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Element, base::IdSpace::Element, false,
                                          base::IdClass::MassElement, base::IdClass::MassProperty};
    using Format = MassScalarFormat;

    MassScalarTable() : m_scalarPoint1(0), m_scalarPoint2(0) {}

    [[nodiscard]] static base::EntityId cardId(const MassScalarCard& card) noexcept { return card.id; }
    std::uint32_t append(const MassScalarCard& card, base::CardKey key);
    [[nodiscard]] MassScalarCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const MassScalarCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& propIdColumn() noexcept { return m_propId; }
    [[nodiscard]] Column<base::EntityId>& scalarPoint1Column() noexcept { return m_scalarPoint1; }
    [[nodiscard]] Column<base::EntityId>& scalarPoint2Column() noexcept { return m_scalarPoint2; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_propId;
    Column<base::EntityId> m_scalarPoint1;
    Column<base::EntityId> m_scalarPoint2;
};

} // namespace oor::model
