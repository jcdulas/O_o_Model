#include "oor/model/cards/superelements/reductionFixedDofs/ReductionFixedDofsTable.hpp"

namespace oor::model
{

namespace
{

// node1 components1 node2 components2 node3 components3 node4 components4 on the first line, then the same pairs on the
// continuation lines.
constexpr DofPairLayout LAYOUT{1, 4};

} // namespace

std::optional<ReductionFixedDofsCard> ReductionFixedDofsFormat::read(FieldReader& reader)
{
    ReductionFixedDofsCard card;
    card.dofs = readDofPairs(reader, LAYOUT);
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> ReductionFixedDofsFormat::check(const ReductionFixedDofsCard& card)
{
    return checkDofPairs(card.dofs);
}

void ReductionFixedDofsFormat::write(const ReductionFixedDofsCard& card, FieldWriter& writer)
{
    writeDofPairs(writer, LAYOUT, card.dofs);
}

std::uint32_t ReductionFixedDofsTable::append(const ReductionFixedDofsCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    std::vector<base::EntityId> nodes;
    std::vector<std::int32_t> components;
    splitDofPairs(card.dofs, nodes, components);
    m_node.push(nodes);
    m_component.push(components);
    return row;
}

ReductionFixedDofsCard ReductionFixedDofsTable::card(std::uint32_t row) const
{
    ReductionFixedDofsCard card;
    card.dofs = joinDofPairs(m_node.get(row), m_component.get(row));
    return card;
}

void ReductionFixedDofsTable::store(std::uint32_t row, const ReductionFixedDofsCard& card)
{
    std::vector<base::EntityId> nodes;
    std::vector<std::int32_t> components;
    splitDofPairs(card.dofs, nodes, components);
    m_node.set(row, nodes);
    m_component.set(row, components);
}

void ReductionFixedDofsTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_node.keepRows(rows);
    m_component.keepRows(rows);
}

void ReductionFixedDofsTable::visitReferences(std::uint32_t row, ReferenceVisitor& visitor)
{
    visitIdList(m_node, row, visitor, "node", ReferenceTarget::Node);
}

} // namespace oor::model
