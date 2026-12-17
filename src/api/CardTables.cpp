#include "oor/api/CardTables.hpp"

#include "oor/analysis/coordinates/CoordinateTransform.hpp"
#include "oor/model/cards/nodes/node/NodeTable.hpp"
#include "oor/model/core/CardRegistry.hpp"
#include "oor/model/format/CardLayouts.hpp"
#include "oor/model/parameters/ParameterValues.hpp"
#include "oor/query/QueryErrors.hpp"
#include "oor/query/operators/ExecutionContext.hpp"
#include "oor/query/plan/Query.hpp"
#include "oor/query/providers/ModelSource.hpp"

#include <algorithm>
#include <utility>

namespace oor::api
{

namespace
{

constexpr std::size_t ROTATION_VALUES = 9;
constexpr std::size_t POSITION_VALUES = 3;

// The categories cardTypesOf lists, by the name a caller gives.
struct CategoryName
{
    const char* name;
    model::CardCategory category;
};

constexpr CategoryName CATEGORIES[] = {
    {"nodes", model::CardCategory::Node},
    {"points", model::CardCategory::Point},
    {"coordinates", model::CardCategory::Coordinate},
    {"elements", model::CardCategory::Element},
    {"properties", model::CardCategory::Property},
    {"materials", model::CardCategory::Material},
    {"loads", model::CardCategory::Load},
    {"constraints", model::CardCategory::Constraint},
    {"methods", model::CardCategory::Method},
};

model::CardCategory categoryNamed(const std::string& name)
{
    for (const CategoryName& entry : CATEGORIES)
        if (name == entry.name)
            return entry.category;
    throw query::QueryError("unknown card category '" + name +
                            "': expected nodes, points, coordinates, elements, properties, materials, loads, "
                            "constraints or methods");
}

// The card types a card table source names: one card type, or every type of the nodes or the points.
std::vector<std::uint16_t> typesOfSource(const std::string& source)
{
    if (source == "nodes")
        return query::typesOfCategory(model::CardCategory::Node);
    if (source == "points")
        return query::typesOfCategory(model::CardCategory::Point);
    const std::optional<std::uint16_t> type = model::CardRegistry::instance().typeIndexOf(source);
    if (!type || *type == model::CardRegistry::UNKNOWN_TYPE)
        throw query::QueryError("unknown card type '" + source +
                                "': expected a card type such as ShellQuad4 or ShellProp, "
                                "\"nodes\" or \"points\"");
    return {*type};
}

std::shared_ptr<query::ModelSource> sourceOf(std::shared_ptr<model::Model> model, const std::string& source)
{
    return std::make_shared<query::ModelSource>(std::move(model), source, typesOfSource(source));
}

std::shared_ptr<const query::QueryTable> runSelect(std::shared_ptr<query::ModelSource> source,
                                                   const std::vector<std::string>& columns)
{
    std::vector<query::SelectItem> items;
    items.reserve(columns.size());
    for (const std::string& name : columns)
        items.push_back(query::SelectItem{name, {}, {}});
    // One thread: the tables a solver reads are made once per run, and the WebAssembly module has no other.
    query::ExecutionContext context;
    return query::Query(std::move(source)).select(std::move(items)).run(context);
}

std::vector<std::string> namesOf(const std::vector<model::LayoutGroupField>& fields)
{
    std::vector<std::string> names; // bounded by the fields of one entry
    names.reserve(fields.size());
    for (const model::LayoutGroupField& field : fields)
        names.push_back(field.name);
    return names;
}

// The group as a record writes it. `isLast`: nothing can follow it in the record (model::LayoutGroup).
CardRecordGroup recordGroupOf(const model::LayoutGroup& group, bool isLast)
{
    CardRecordGroup result;
    result.name = group.name;
    result.fields = namesOf(group.fields);
    result.countField = group.countField;
    result.fixedCount = group.fixedCount;
    if (!group.countField.empty())
        result.count = CardRecordCount::ByField;
    else if (group.fixedCount > 0)
        result.count = CardRecordCount::Fixed;
    else
        result.count = isLast ? CardRecordCount::ToTheEnd : CardRecordCount::Given;
    if (group.list)
        result.listFields = namesOf(group.list->fields);
    return result;
}

CardRecordForm recordFormOf(const std::string& name, const model::CardLayout& layout)
{
    CardRecordForm form;
    form.name = name;
    for (const model::LayoutField& field : layout.fields)
        form.fields.push_back(field.name);
    const auto addGroup = [&](const model::LayoutGroup& group)
    {
        const bool isLast = form.groups.size() == layout.nextGroups.size() && !layout.sections;
        form.groups.push_back(recordGroupOf(group, isLast));
        std::vector<std::string> names = form.groups.back().fields;
        const std::vector<std::string>& listed = form.groups.back().listFields;
        names.insert(names.end(), listed.begin(), listed.end());
        form.repeated.push_back(std::move(names));
    };
    if (layout.group)
        addGroup(*layout.group);
    for (const model::LayoutGroup& group : layout.nextGroups)
        addGroup(group);
    if (layout.sections)
        for (const model::LayoutSectionKind& kind : layout.sections->kinds)
        {
            form.sections.push_back(kind.key);
            form.sectionForms.push_back(
                {kind.key, namesOf(kind.fields), kind.list ? namesOf(kind.list->fields) : std::vector<std::string>{}});
        }
    return form;
}

} // namespace

CardTableColumns cardTableColumns(const std::string& source)
{
    // The columns do not depend on the cards there are: an empty model gives them.
    const auto model = std::make_shared<model::Model>();
    CardTableColumns result;
    for (const query::ColumnDescription& column : sourceOf(model, source)->columns())
    {
        if (column.origin == query::ColumnOrigin::Stored)
            result.stored.push_back(column.name);
        else
            result.computed.push_back(column.name);
    }
    return result;
}

std::vector<CardRecordForm> cardRecordForms(const std::string& card)
{
    const model::CardLayout* layout = model::CardLayouts::standard()->find(card);
    if (layout == nullptr)
        throw query::QueryError("unknown card type '" + card +
                                "': expected a card type such as ShellQuad4 or ShellProp");
    std::vector<CardRecordForm> forms;
    if (layout->forms.empty())
        forms.push_back(recordFormOf({}, *layout));
    for (const model::CardForm& form : layout->forms)
        forms.push_back(recordFormOf(form.name, form.layout));
    return forms;
}

std::shared_ptr<const query::QueryTable> cardTable(const Deck& deck, const std::string& source,
                                                   const std::vector<std::string>& columns)
{
    std::shared_ptr<query::ModelSource> cards = sourceOf(deck.model(), source);
    if (!columns.empty())
        return runSelect(std::move(cards), columns);
    std::vector<std::string> stored;
    for (const query::ColumnDescription& column : cards->columns())
        if (column.origin == query::ColumnOrigin::Stored)
            stored.push_back(column.name);
    return runSelect(std::move(cards), stored);
}

std::vector<std::string> cardTypesOf(const Deck& deck, const std::string& category)
{
    const model::CardCategory wanted = categoryNamed(category);
    const model::CardRegistry& registry = model::CardRegistry::instance();
    std::vector<std::string> names;
    for (std::uint16_t type = 0; type < registry.size(); ++type)
    {
        if (type == model::CardRegistry::UNKNOWN_TYPE || registry.entry(type).info.category != wanted)
            continue;
        const model::CardTable* table = deck.model()->findTable(type);
        if (table != nullptr && table->rows().aliveCount() > 0)
            names.emplace_back(registry.entry(type).info.name);
    }
    std::sort(names.begin(), names.end());
    return names;
}

std::string offsetDefinition(const Deck& deck)
{
    const std::optional<model::ModelParameter> given = model::modelParameter(*deck.model(), "OffsetDefinition");
    if (!given)
        return "ElemOffsetsOnly";
    switch (given->kind)
    {
    case model::ModelParameterKind::Integer:
        return std::to_string(given->integerValue);
    case model::ModelParameterKind::Real:
        return std::to_string(given->realValue);
    case model::ModelParameterKind::Text:
        break;
    }
    return given->textValue;
}

bool hasDisplacementFrames(const Deck& deck)
{
    const auto* nodes = deck.model()->findTable<model::NodeTable>();
    if (!nodes)
        return false;
    const auto& rows = nodes->rows();
    for (std::uint32_t i = 0; i < rows.rowCount(); ++i)
        if (nodes->displacementFrameId(i) != 0 && rows.isAlive(i))
            return true;
    return false;
}

std::vector<double> displacementRotations(const Deck& deck)
{
    // The grid points in the rows of the "nodes" table: their displacementFrameId and their position in the basic
    // system, from which the directions of a curvilinear displacementFrameId system are taken.
    const std::shared_ptr<const query::QueryTable> nodes =
        cardTable(deck, "nodes", {"displacementFrameId", "xyzGlobal"});
    const auto& frames = nodes->column("displacementFrameId");
    const auto cds = frames.as<std::int32_t>();
    const auto positions = nodes->column("xyzGlobal").child()->as<double>();
    analysis::CoordinateTransform transform(*deck.model());
    std::vector<double> rotations(cds.size() * ROTATION_VALUES);
    for (std::size_t row = 0; row < cds.size(); ++row)
    {
        // A blank displacementFrameId is the basic system.
        const auto cd = frames.isNull(row) ? base::EntityId{0} : cds[row];
        const base::Vec3 position{positions[POSITION_VALUES * row], positions[POSITION_VALUES * row + 1],
                                  positions[POSITION_VALUES * row + 2]};
        const base::Mat3 rotation = transform.displacementRotation(cd, position);
        std::copy(rotation.values.begin(), rotation.values.end(), rotations.begin() + row * ROTATION_VALUES);
    }
    return rotations;
}

ModelVersions modelVersions(const Deck& deck)
{
    return {deck.model()->structureVersion(), deck.model()->contentVersion(), deck.model()->controlVersion()};
}

} // namespace oor::api
