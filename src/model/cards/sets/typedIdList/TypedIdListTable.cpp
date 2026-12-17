#include "oor/model/cards/sets/typedIdList/TypedIdListTable.hpp"

namespace oor::model
{

namespace
{

constexpr int FIRST_ID_FIELD = 3;

struct NamedKind
{
    TypedIdListKind kind;
    std::string_view name;
};

// The words of the kinds: Node and GeomPoint are the names of card types, the others words of their own.
constexpr NamedKind KINDS[] = {
    {TypedIdListKind::Grid, "Node"},
    {TypedIdListKind::Element, "Elements"},
    {TypedIdListKind::Point, "GeomPoint"},
    {TypedIdListKind::Property, "Property"},
    {TypedIdListKind::RigidIncluded, "RigidElemsIncluded"},
    {TypedIdListKind::RigidExcluded, "RigidElemsExcluded"},
    {TypedIdListKind::Module, "Module"},
};

} // namespace

std::string_view TypedIdListFormat::kindName(TypedIdListKind kind)
{
    for (const NamedKind& entry : KINDS)
    {
        if (entry.kind == kind)
            return entry.name;
    }
    return {};
}

std::optional<TypedIdListKind> TypedIdListFormat::kindFromName(std::string_view name)
{
    for (const NamedKind& entry : KINDS)
    {
        if (name == entry.name)
            return entry.kind;
    }
    return std::nullopt;
}

std::optional<TypedIdListCard> TypedIdListFormat::read(FieldReader& reader)
{
    TypedIdListCard card;
    card.id = reader.requiredInteger(1, "id");
    if (const auto kind = kindFromName(reader.text(2)))
        card.kind = *kind;
    else
        reader.error(
            "card.bad-value",
            std::string("kind") +
                " must be Node, Elements, GeomPoint, Property, RigidElemsIncluded, RigidElemsExcluded or Module",
            "kind");
    card.ids = readIdRuns(reader, FIRST_ID_FIELD, "ids");
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> TypedIdListFormat::check(const TypedIdListCard& card)
{
    if (card.id <= 0)
        return CardProblem{"card.bad-id", "the set ID must be a positive integer", "id"};
    return checkIdRuns(card.ids, "ids", IdSign::NotNegative);
}

void TypedIdListFormat::write(const TypedIdListCard& card, FieldWriter& writer)
{
    writer.integer(1, card.id);
    writer.text(2, kindName(card.kind));
    writeIdRuns(writer, FIRST_ID_FIELD, card.ids, writer.compressesRanges());
}

std::uint32_t TypedIdListTable::append(const TypedIdListCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    m_id.push(card.id);
    m_kind.push(static_cast<std::uint8_t>(card.kind));
    m_runs.push(toPairs(card.ids));
    return row;
}

TypedIdListCard TypedIdListTable::card(std::uint32_t row) const
{
    TypedIdListCard card;
    card.id = m_id.get(row);
    card.kind = static_cast<TypedIdListKind>(m_kind.get(row));
    card.ids = toIdRuns(m_runs.get(row));
    return card;
}

void TypedIdListTable::store(std::uint32_t row, const TypedIdListCard& card)
{
    m_id.set(row, card.id);
    m_kind.set(row, static_cast<std::uint8_t>(card.kind));
    m_runs.set(row, toPairs(card.ids));
}

void TypedIdListTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_id.keepRows(rows);
    m_kind.keepRows(rows);
    m_runs.keepRows(rows);
}

void TypedIdListTable::visitReferences(std::uint32_t row, ReferenceVisitor& visitor)
{
    switch (static_cast<TypedIdListKind>(m_kind.get(row)))
    {
    case TypedIdListKind::Grid:
        visitIdRuns(m_runs, row, visitor, "ids", ReferenceTarget::Node, ReferenceTarget::NodeInRange);
        break;
    case TypedIdListKind::Element:
    case TypedIdListKind::RigidIncluded:
    case TypedIdListKind::RigidExcluded:
        visitIdRuns(m_runs, row, visitor, "ids", ReferenceTarget::Element, ReferenceTarget::ElementInRange);
        break;
    case TypedIdListKind::Property:
        // A single ID is expected to exist; a range stands for the properties that exist between its ends, which
        // follow a renumbering of the properties and may name nothing.
        visitIdRuns(m_runs, row, visitor, "ids", ReferenceTarget::Property, ReferenceTarget::PropertyInRange);
        break;
    case TypedIdListKind::Point:
    case TypedIdListKind::Module:
        break; // aero points and modules are not cards of the model
    }
}

} // namespace oor::model
