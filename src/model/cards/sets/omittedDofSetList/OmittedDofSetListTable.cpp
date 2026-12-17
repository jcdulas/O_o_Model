#include "oor/model/cards/sets/omittedDofSetList/OmittedDofSetListTable.hpp"

#include "oor/base/text/DigitSets.hpp"
#include "oor/model/format/DigitSetField.hpp"

namespace oor::model
{

namespace
{

constexpr int FIRST_POINT_FIELD = 2;

} // namespace

std::optional<OmittedDofSetListCard> OmittedDofSetListFormat::read(FieldReader& reader)
{
    OmittedDofSetListCard card;
    card.components = sortedDigitSet(reader, reader.integer(1, "components", 0), "components");
    card.nodes = readIdRuns(reader, FIRST_POINT_FIELD, "nodes");
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> OmittedDofSetListFormat::check(const OmittedDofSetListCard& card)
{
    if (!base::isComponentSet(card.components))
        return CardProblem{"card.bad-value", "components must be 0 or a list of the digits 1 to 6, each at most once",
                           "components"};
    return checkIdRuns(card.nodes, "nodes");
}

void OmittedDofSetListFormat::write(const OmittedDofSetListCard& card, FieldWriter& writer)
{
    writer.integerUnlessDefault(1, card.components, 0);
    writeIdRuns(writer, FIRST_POINT_FIELD, card.nodes, writer.compressesRanges());
}

std::uint32_t OmittedDofSetListTable::append(const OmittedDofSetListCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    m_components.push(card.components);
    m_runs.push(toPairs(card.nodes));
    return row;
}

OmittedDofSetListCard OmittedDofSetListTable::card(std::uint32_t row) const
{
    OmittedDofSetListCard card;
    card.components = m_components.get(row);
    card.nodes = toIdRuns(m_runs.get(row));
    return card;
}

void OmittedDofSetListTable::store(std::uint32_t row, const OmittedDofSetListCard& card)
{
    m_components.set(row, card.components);
    m_runs.set(row, toPairs(card.nodes));
}

void OmittedDofSetListTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_components.keepRows(rows);
    m_runs.keepRows(rows);
}

void OmittedDofSetListTable::visitReferences(std::uint32_t row, ReferenceVisitor& visitor)
{
    // The two ends of a Through range are visited; the points between them keep their IDs (a renumbering of a model
    // that has Through ranges must renumber the points in order).
    visitIdRuns(m_runs, row, visitor, "nodes", ReferenceTarget::Node, ReferenceTarget::NodeInRange);
}

} // namespace oor::model
