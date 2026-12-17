#include "oor/model/cards/sets/generalizedDofSetList/GeneralizedDofSetListTable.hpp"

#include "oor/base/text/DigitSets.hpp"
#include "oor/model/format/DigitSetField.hpp"

namespace oor::model
{

namespace
{

constexpr int FIRST_POINT_FIELD = 2;

} // namespace

std::optional<GeneralizedDofSetListCard> GeneralizedDofSetListFormat::read(FieldReader& reader)
{
    GeneralizedDofSetListCard card;
    card.components = sortedDigitSet(reader, reader.integer(1, "components", 0), "components");
    card.nodes = readIdRuns(reader, FIRST_POINT_FIELD, "nodes");
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> GeneralizedDofSetListFormat::check(const GeneralizedDofSetListCard& card)
{
    if (!base::isComponentSet(card.components))
        return CardProblem{"card.bad-value", "components must be 0 or a list of the digits 1 to 6, each at most once",
                           "components"};
    return checkIdRuns(card.nodes, "nodes");
}

void GeneralizedDofSetListFormat::write(const GeneralizedDofSetListCard& card, FieldWriter& writer)
{
    writer.integerUnlessDefault(1, card.components, 0);
    writeIdRuns(writer, FIRST_POINT_FIELD, card.nodes, writer.compressesRanges());
}

std::uint32_t GeneralizedDofSetListTable::append(const GeneralizedDofSetListCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    m_components.push(card.components);
    m_runs.push(toPairs(card.nodes));
    return row;
}

GeneralizedDofSetListCard GeneralizedDofSetListTable::card(std::uint32_t row) const
{
    GeneralizedDofSetListCard card;
    card.components = m_components.get(row);
    card.nodes = toIdRuns(m_runs.get(row));
    return card;
}

void GeneralizedDofSetListTable::store(std::uint32_t row, const GeneralizedDofSetListCard& card)
{
    m_components.set(row, card.components);
    m_runs.set(row, toPairs(card.nodes));
}

void GeneralizedDofSetListTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_components.keepRows(rows);
    m_runs.keepRows(rows);
}

void GeneralizedDofSetListTable::visitReferences(std::uint32_t row, ReferenceVisitor& visitor)
{
    // The two ends of a Through range are visited; the points between them keep their IDs (a renumbering of a model
    // that has Through ranges must renumber the points in order).
    visitIdRuns(m_runs, row, visitor, "nodes", ReferenceTarget::Node, ReferenceTarget::NodeInRange);
}

} // namespace oor::model
