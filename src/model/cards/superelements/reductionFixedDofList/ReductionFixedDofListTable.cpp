#include "oor/model/cards/superelements/reductionFixedDofList/ReductionFixedDofListTable.hpp"

#include "oor/base/text/DigitSets.hpp"
#include "oor/model/format/DigitSetField.hpp"

namespace oor::model
{

namespace
{

constexpr int FIRST_POINT_FIELD = 2;

} // namespace

std::optional<ReductionFixedDofListCard> ReductionFixedDofListFormat::read(FieldReader& reader)
{
    ReductionFixedDofListCard card;
    card.components = sortedDigitSet(reader, reader.integer(1, "components", 0), "components");
    card.nodes = readIdRuns(reader, FIRST_POINT_FIELD, "nodes");
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> ReductionFixedDofListFormat::check(const ReductionFixedDofListCard& card)
{
    if (!base::isComponentSet(card.components))
        return CardProblem{
            "card.bad-value",
            std::string(CardProblem::FIELD) + " must be 0 or a list of the digits 1 to 6, each at most once",
            "components"};
    return checkIdRuns(card.nodes, "nodes");
}

void ReductionFixedDofListFormat::write(const ReductionFixedDofListCard& card, FieldWriter& writer)
{
    writer.integerUnlessDefault(1, card.components, 0);
    writeIdRuns(writer, FIRST_POINT_FIELD, card.nodes, writer.compressesRanges());
}

std::uint32_t ReductionFixedDofListTable::append(const ReductionFixedDofListCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    m_components.push(card.components);
    m_runs.push(toPairs(card.nodes));
    return row;
}

ReductionFixedDofListCard ReductionFixedDofListTable::card(std::uint32_t row) const
{
    ReductionFixedDofListCard card;
    card.components = m_components.get(row);
    card.nodes = toIdRuns(m_runs.get(row));
    return card;
}

void ReductionFixedDofListTable::store(std::uint32_t row, const ReductionFixedDofListCard& card)
{
    m_components.set(row, card.components);
    m_runs.set(row, toPairs(card.nodes));
}

void ReductionFixedDofListTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_components.keepRows(rows);
    m_runs.keepRows(rows);
}

void ReductionFixedDofListTable::visitReferences(std::uint32_t row, ReferenceVisitor& visitor)
{
    // The two ends of a Through range are visited; the points between them keep their IDs.
    visitIdRuns(m_runs, row, visitor, "nodes", ReferenceTarget::Node, ReferenceTarget::NodeInRange);
}

} // namespace oor::model
