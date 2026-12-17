#include "oor/model/cards/tables/tableMaterialShifted/TableMaterialShiftedTable.hpp"

#include <cmath>

namespace oor::model
{

std::optional<TableMaterialShiftedCard> TableMaterialShiftedFormat::read(FieldReader& reader)
{
    TableMaterialShiftedCard card;
    card.id = reader.requiredInteger(1, "id");
    card.abscissaShift = reader.real(2, "abscissaShift", 0.0);
    for (int field = 3; field < FIRST_TABLE_DATA_FIELD; ++field)
    {
        if (!reader.isBlank(field))
            reader.error("card.bad-value", "fields 3 to 8 of a " + std::string(reader.cardName()) + " are not used",
                         "abscissaShift");
    }
    readTablePoints(reader, FIRST_TABLE_DATA_FIELD, card.x, card.y);
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> TableMaterialShiftedFormat::check(const TableMaterialShiftedCard& card)
{
    if (card.id == 0)
        return CardProblem{"card.bad-id", "the table ID must not be zero", "id"};
    if (!std::isfinite(card.abscissaShift))
        return CardProblem{"card.bad-value", std::string(CardProblem::FIELD) + " must be a finite number",
                           "abscissaShift"};
    return checkTablePoints(card.x, card.y, TableAxis::Linear, TableAxis::Linear);
}

void TableMaterialShiftedFormat::write(const TableMaterialShiftedCard& card, FieldWriter& writer)
{
    writer.integer(1, card.id);
    writer.realUnlessDefault(2, card.abscissaShift, 0.0);
    writeTablePoints(writer, FIRST_TABLE_DATA_FIELD, card.x, card.y);
}

std::uint32_t TableMaterialShiftedTable::append(const TableMaterialShiftedCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    m_id.push(card.id);
    m_abscissaShift.push(card.abscissaShift);
    m_x.push(card.x);
    m_y.push(card.y);
    return row;
}

TableMaterialShiftedCard TableMaterialShiftedTable::card(std::uint32_t row) const
{
    TableMaterialShiftedCard card;
    card.id = m_id.get(row);
    card.abscissaShift = m_abscissaShift.get(row);
    const auto x = m_x.get(row);
    const auto y = m_y.get(row);
    card.x.assign(x.begin(), x.end());
    card.y.assign(y.begin(), y.end());
    return card;
}

void TableMaterialShiftedTable::store(std::uint32_t row, const TableMaterialShiftedCard& card)
{
    m_id.set(row, card.id);
    m_abscissaShift.set(row, card.abscissaShift);
    m_x.set(row, card.x);
    m_y.set(row, card.y);
}

void TableMaterialShiftedTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_id.keepRows(rows);
    m_abscissaShift.keepRows(rows);
    m_x.keepRows(rows);
    m_y.keepRows(rows);
}

// y = yT(x - abscissaShift): the points are looked up at x - abscissaShift.
double TableMaterialShiftedTable::evaluate(const TableMaterialShiftedCard& card, double x) noexcept
{
    return interpolateTable(card.x, card.y, TableAxis::Linear, TableAxis::Linear, x - card.abscissaShift);
}

double TableMaterialShiftedTable::evaluateRow(std::uint32_t row, double x) const
{
    return interpolateTable(m_x.get(row), m_y.get(row), TableAxis::Linear, TableAxis::Linear,
                            x - m_abscissaShift.get(row));
}

void TableMaterialShiftedTable::evaluateRow(std::uint32_t row, std::span<const double> x, std::span<double> y) const
{
    const auto xs = m_x.get(row);
    const auto ys = m_y.get(row);
    const double abscissaShift = m_abscissaShift.get(row);
    for (std::size_t index = 0; index < x.size() && index < y.size(); ++index)
        y[index] = interpolateTable(xs, ys, TableAxis::Linear, TableAxis::Linear, x[index] - abscissaShift);
}

} // namespace oor::model
