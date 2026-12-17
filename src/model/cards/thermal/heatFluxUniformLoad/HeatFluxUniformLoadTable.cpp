#include "oor/model/cards/thermal/heatFluxUniformLoad/HeatFluxUniformLoadTable.hpp"

#include <string>

namespace oor::model
{

std::optional<HeatFluxUniformLoadCard> HeatFluxUniformLoadFormat::read(FieldReader& reader)
{
    HeatFluxUniformLoadCard card;
    card.id = reader.requiredInteger(1, "id");
    card.heatFlux = reader.requiredReal(2, "heatFlux");
    card.elements = readThermalRuns(reader, 3, "elements", false);
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> HeatFluxUniformLoadFormat::check(const HeatFluxUniformLoadCard& card)
{
    if (card.id <= 0)
        return CardProblem{"card.bad-id", "the load set ID must be a positive integer", "id"};
    for (const ThermalRun& run : card.elements)
    {
        if (run.increment != 1)
            return CardProblem{"card.bad-value",
                               std::string("a range of this card has no ") + std::string(CardProblem::FIELD),
                               "increment"};
    }
    return checkThermalRuns(card.elements, "elements", true);
}

void HeatFluxUniformLoadFormat::write(const HeatFluxUniformLoadCard& card, FieldWriter& writer)
{
    writer.integer(1, card.id);
    writer.real(2, card.heatFlux);
    writeThermalRuns(writer, 3, card.elements);
}

std::uint32_t HeatFluxUniformLoadTable::append(const HeatFluxUniformLoadCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    m_id.push(card.id);
    m_heatFlux.push(card.heatFlux);
    m_runs.push(toThermalTriples(card.elements));
    return row;
}

HeatFluxUniformLoadCard HeatFluxUniformLoadTable::card(std::uint32_t row) const
{
    HeatFluxUniformLoadCard card;
    card.id = m_id.get(row);
    card.heatFlux = m_heatFlux.get(row);
    card.elements = toThermalRuns(m_runs.get(row));
    return card;
}

void HeatFluxUniformLoadTable::store(std::uint32_t row, const HeatFluxUniformLoadCard& card)
{
    m_id.set(row, card.id);
    m_heatFlux.set(row, card.heatFlux);
    m_runs.set(row, toThermalTriples(card.elements));
}

void HeatFluxUniformLoadTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_id.keepRows(rows);
    m_heatFlux.keepRows(rows);
    m_runs.keepRows(rows);
}

void HeatFluxUniformLoadTable::visitReferences(std::uint32_t row, ReferenceVisitor& visitor)
{
    visitThermalRuns(m_runs, row, visitor, "elements", ReferenceTarget::SurfaceElement,
                     ReferenceTarget::SurfaceElementInRange);
}

} // namespace oor::model
