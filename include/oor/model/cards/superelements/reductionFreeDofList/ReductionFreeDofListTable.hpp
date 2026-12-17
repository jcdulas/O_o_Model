#pragma once

#include "oor/model/cards/superelements/reductionFreeDofList/ReductionFreeDofListCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"
#include "oor/model/storage/VariableLengthColumn.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace oor::model
{

struct ReductionFreeDofListFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const ReductionFreeDofListCard& card);
    [[nodiscard]] static std::optional<ReductionFreeDofListCard> read(FieldReader& reader);
    static void write(const ReductionFreeDofListCard& card, FieldWriter& writer);
};

// All the ReductionFreeDofList cards. A card has no ID (IdSpace::None, category Set, like the FreeBoundaryDofSetList it
// equals). The points of every card are one column of (first, last) runs.
class ReductionFreeDofListTable final : public TypedTable<ReductionFreeDofListTable, ReductionFreeDofListCard>
{
public:
    static constexpr std::string_view NAME = "ReductionFreeDofList";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Set, base::IdSpace::None};
    using Format = ReductionFreeDofListFormat;

    [[nodiscard]] static base::EntityId cardId(const ReductionFreeDofListCard&) noexcept { return 0; }
    std::uint32_t append(const ReductionFreeDofListCard& card, base::CardKey key);
    [[nodiscard]] ReductionFreeDofListCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const ReductionFreeDofListCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t) const { return 0; }
    void setIdAtRow(std::uint32_t, base::EntityId) {}
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<std::int32_t>& componentsColumn() noexcept { return m_components; }
    [[nodiscard]] VariableLengthColumn<std::array<base::EntityId, 2>>& runsColumn() noexcept { return m_runs; }
    [[nodiscard]] Column<std::uint8_t>& allColumn() noexcept { return m_all; }

private:
    Column<std::int32_t> m_components;
    VariableLengthColumn<std::array<base::EntityId, 2>> m_runs;
    Column<std::uint8_t> m_all;
};

} // namespace oor::model
