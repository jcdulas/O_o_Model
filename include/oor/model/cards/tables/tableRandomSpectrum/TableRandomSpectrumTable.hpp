#pragma once

#include "oor/model/cards/tables/tableRandomSpectrum/TableRandomSpectrumCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"
#include "oor/model/storage/VariableLengthColumn.hpp"

#include <optional>
#include <span>
#include <vector>

namespace oor::model
{

struct TableRandomSpectrumFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const TableRandomSpectrumCard& card);
    [[nodiscard]] static std::optional<TableRandomSpectrumCard> read(FieldReader& reader);
    static void write(const TableRandomSpectrumCard& card, FieldWriter& writer);
};

// All the TableRandomSpectrum cards. The ID is a random table ID, in the ID space that TableGustSpectrum shares
// (IdSpace::RandomTable): the id of a RandomSpectralDensity card names either. The points of every table are two lists
// (x, y) in CSR form.
class TableRandomSpectrumTable final : public TypedTable<TableRandomSpectrumTable, TableRandomSpectrumCard>
{
public:
    static constexpr std::string_view NAME = "TableRandomSpectrum";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Table, base::IdSpace::RandomTable};
    using Format = TableRandomSpectrumFormat;

    [[nodiscard]] static base::EntityId cardId(const TableRandomSpectrumCard& card) noexcept { return card.id; }
    std::uint32_t append(const TableRandomSpectrumCard& card, base::CardKey key);
    [[nodiscard]] TableRandomSpectrumCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const TableRandomSpectrumCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t, ReferenceVisitor&) override {} // a table refers to no card

    // The power spectral density at frequency x (NaN where it is not defined), as TableDynamic gives its value:
    // interpolated in the scales of xAxisKind and yAxisKind, the first and the last segment extended outside, the mean
    // at a jump.
    [[nodiscard]] static double evaluate(const TableRandomSpectrumCard& card, double x) noexcept;
    [[nodiscard]] double evaluateRow(std::uint32_t row, double x) const;
    void evaluateRow(std::uint32_t row, std::span<const double> x, std::span<double> y) const;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<std::uint8_t>& xAxisKindColumn() noexcept { return m_xAxisKind; }
    [[nodiscard]] Column<std::uint8_t>& yAxisKindColumn() noexcept { return m_yAxisKind; }
    [[nodiscard]] VariableLengthColumn<double>& xColumn() noexcept { return m_x; }
    [[nodiscard]] VariableLengthColumn<double>& yColumn() noexcept { return m_y; }

private:
    Column<base::EntityId> m_id;
    Column<std::uint8_t> m_xAxisKind;
    Column<std::uint8_t> m_yAxisKind;
    VariableLengthColumn<double> m_x;
    VariableLengthColumn<double> m_y;
};

} // namespace oor::model
