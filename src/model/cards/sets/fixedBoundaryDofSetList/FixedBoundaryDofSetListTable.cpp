#include "oor/model/cards/sets/fixedBoundaryDofSetList/FixedBoundaryDofSetListTable.hpp"

#include "oor/base/text/DigitSets.hpp"
#include "oor/model/format/DigitSetField.hpp"

namespace oor::model
{

namespace
{

constexpr int FIRST_POINT_FIELD = 2;

} // namespace

std::optional<FixedBoundaryDofSetListCard> FixedBoundaryDofSetListFormat::read(FieldReader& reader)
{
    FixedBoundaryDofSetListCard card;
    card.components = sortedDigitSet(reader, reader.integer(1, "components", 0), "components");
    card.nodes = readIdRuns(reader, FIRST_POINT_FIELD, "nodes");
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> FixedBoundaryDofSetListFormat::check(const FixedBoundaryDofSetListCard& card)
{
    if (!base::isComponentSet(card.components))
        return CardProblem{"card.bad-value", "components must be 0 or a list of the digits 1 to 6, each at most once",
                           "components"};
    return checkIdRuns(card.nodes, "nodes");
}

void FixedBoundaryDofSetListFormat::write(const FixedBoundaryDofSetListCard& card, FieldWriter& writer)
{
    writer.integerUnlessDefault(1, card.components, 0);
    writeIdRuns(writer, FIRST_POINT_FIELD, card.nodes, writer.compressesRanges());
}

std::uint32_t FixedBoundaryDofSetListTable::append(const FixedBoundaryDofSetListCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    m_components.push(card.components);
    m_runs.push(toPairs(card.nodes));
    return row;
}

FixedBoundaryDofSetListCard FixedBoundaryDofSetListTable::card(std::uint32_t row) const
{
    FixedBoundaryDofSetListCard card;
    card.components = m_components.get(row);
    card.nodes = toIdRuns(m_runs.get(row));
    return card;
}

void FixedBoundaryDofSetListTable::store(std::uint32_t row, const FixedBoundaryDofSetListCard& card)
{
    m_components.set(row, card.components);
    m_runs.set(row, toPairs(card.nodes));
}

void FixedBoundaryDofSetListTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_components.keepRows(rows);
    m_runs.keepRows(rows);
}

void FixedBoundaryDofSetListTable::visitReferences(std::uint32_t row, ReferenceVisitor& visitor)
{
    // The two ends of a Through range are visited; the points between them keep their IDs (a renumbering of a model
    // that has Through ranges must renumber the points in order).
    visitIdRuns(m_runs, row, visitor, "nodes", ReferenceTarget::Node, ReferenceTarget::NodeInRange);
}

} // namespace oor::model
