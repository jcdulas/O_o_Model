#include "oor/model/cards/loads/pointMomentLoadNormal/PointMomentLoadNormalTable.hpp"

namespace oor::model
{

std::optional<PointMomentLoadNormalCard> PointMomentLoadNormalFormat::read(FieldReader& reader)
{
    PointMomentLoadNormalCard card;
    card.id = reader.requiredInteger(1, "id");
    card.node = reader.requiredInteger(2, "node");
    card.magnitude = reader.requiredReal(3, "magnitude");
    card.node1 = reader.requiredInteger(4, "node1");
    card.node2 = reader.requiredInteger(5, "node2");
    card.node3 = reader.requiredInteger(6, "node3");
    card.node4 = reader.requiredInteger(7, "node4");
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> PointMomentLoadNormalFormat::check(const PointMomentLoadNormalCard& card)
{
    if (card.id <= 0)
        return CardProblem{"card.bad-id", "the load set ID must be a positive integer", "id"};
    if (card.node <= 0)
        return CardProblem{"card.bad-id", "the grid point ID must be a positive integer", "node"};
    if (card.node1 <= 0)
        return CardProblem{"card.bad-id", "the grid point ID must be a positive integer", "node1"};
    if (card.node2 <= 0)
        return CardProblem{"card.bad-id", "the grid point ID must be a positive integer", "node2"};
    if (card.node3 <= 0)
        return CardProblem{"card.bad-id", "the grid point ID must be a positive integer", "node3"};
    if (card.node4 <= 0)
        return CardProblem{"card.bad-id", "the grid point ID must be a positive integer", "node4"};
    // format: node1 and node2 may not be coincident, nor node3 and node4; the same point certainly is.
    if (card.node1 == card.node2)
        return CardProblem{"card.bad-value",
                           CardProblem::fieldNamed("node1") + " and " + std::string(CardProblem::FIELD) +
                               " define an axis and must differ",
                           "node2"};
    if (card.node3 == card.node4)
        return CardProblem{"card.bad-value",
                           CardProblem::fieldNamed("node3") + " and " + std::string(CardProblem::FIELD) +
                               " define an axis and must differ",
                           "node4"};
    return std::nullopt;
}

void PointMomentLoadNormalFormat::write(const PointMomentLoadNormalCard& card, FieldWriter& writer)
{
    writer.integer(1, card.id);
    writer.integer(2, card.node);
    writer.real(3, card.magnitude);
    writer.integer(4, card.node1);
    writer.integer(5, card.node2);
    writer.integer(6, card.node3);
    writer.integer(7, card.node4);
}

std::uint32_t PointMomentLoadNormalTable::append(const PointMomentLoadNormalCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    m_id.push(card.id);
    m_node.push(card.node);
    m_magnitude.push(card.magnitude);
    m_node1.push(card.node1);
    m_node2.push(card.node2);
    m_node3.push(card.node3);
    m_node4.push(card.node4);
    return row;
}

PointMomentLoadNormalCard PointMomentLoadNormalTable::card(std::uint32_t row) const
{
    return PointMomentLoadNormalCard{m_id.get(row),    m_node.get(row),  m_magnitude.get(row), m_node1.get(row),
                                     m_node2.get(row), m_node3.get(row), m_node4.get(row)};
}

void PointMomentLoadNormalTable::store(std::uint32_t row, const PointMomentLoadNormalCard& card)
{
    m_id.set(row, card.id);
    m_node.set(row, card.node);
    m_magnitude.set(row, card.magnitude);
    m_node1.set(row, card.node1);
    m_node2.set(row, card.node2);
    m_node3.set(row, card.node3);
    m_node4.set(row, card.node4);
}

void PointMomentLoadNormalTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_id.keepRows(rows);
    m_node.keepRows(rows);
    m_magnitude.keepRows(rows);
    m_node1.keepRows(rows);
    m_node2.keepRows(rows);
    m_node3.keepRows(rows);
    m_node4.keepRows(rows);
}

void PointMomentLoadNormalTable::visitReferences(std::uint32_t row, ReferenceVisitor& visitor)
{
    m_node.set(row, visitor.visit("node", ReferenceTarget::Node, m_node.get(row)));
    m_node1.set(row, visitor.visit("node1", ReferenceTarget::Node, m_node1.get(row)));
    m_node2.set(row, visitor.visit("node2", ReferenceTarget::Node, m_node2.get(row)));
    m_node3.set(row, visitor.visit("node3", ReferenceTarget::Node, m_node3.get(row)));
    m_node4.set(row, visitor.visit("node4", ReferenceTarget::Node, m_node4.get(row)));
}

} // namespace oor::model
