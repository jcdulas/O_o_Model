#include "DesignQuerySupport.hpp"
#include "oor/model/cards/optimisation/designRespCombined/DesignRespCombinedTable.hpp"
#include "oor/model/cards/optimisation/designRespStructural/DesignRespStructuralReferences.hpp"
#include "oor/model/cards/optimisation/designRespStructural/DesignRespStructuralTable.hpp"
#include "oor/model/cards/optimisation/designRespUserRoutine/DesignRespUserRoutineTable.hpp"
#include "oor/query/named/TableBuilder.hpp"
#include "oor/query/named/topology/t9_design/DesignQueries.hpp"

#include <algorithm>

namespace oor::query
{

namespace
{

// Collects the numbers a DesignRespStructural names.
class TargetCollector final : public model::ReferenceVisitor
{
public:
    base::EntityId visit(std::string_view, model::ReferenceTarget, base::EntityId id) override
    {
        if (id > 0)
            ids.push_back(id);
        return id;
    }
    std::vector<base::EntityId> ids;
};

// The response types whose attributes<i> name no card but are what the response measures, given as integers: the
// component 1 to 6 of a StabilityDerivative (its attribute1, the format of DesignRespStructural). Their targets are
// their integer attributes<i> as written.
bool attributesAreTargets(const std::string& rtype)
{
    return rtype == "StabilityDerivative";
}

// One response of any of the three cards, as the table shows it.
struct ResponseRow
{
    std::int32_t id = 0;
    std::string label;
    std::string type;
    std::string propertyType; // empty: null
    std::int32_t region = 0;
    std::string attributeA; // empty: null
    std::string attributeB;
    std::vector<std::int32_t> targets;
    std::string card;          // DesignRespStructural, DesignRespCombined, DesignRespUserRoutine
    std::int32_t equation = 0; // the DesignEquation of a DesignRespCombined; 0: null
    std::string function;      // the function of a DesignRespCombined
    std::string method;        // its EigenMethodSelection; empty: null
    double constant1 = 0.0;    // its C1 and C2, with a function
    double constant2 = 0.0;
    std::string group;    // the groupName of a DesignRespUserRoutine
    std::string userType; // the kind of a DesignRespUserRoutine
};

std::string textOf(const model::DesignValue& value)
{
    return value.isBlank() ? std::string() : model::describeDesignValue(value);
}

template <typename TableT, typename Body>
void forEachCard(const model::Model& model, Body&& body)
{
    const TableT* table = model.findTable<TableT>();
    if (table == nullptr)
        return;
    const model::RowBook& rows = table->rows();
    for (std::uint32_t row = 0; row < rows.rowCount(); ++row)
    {
        if (rows.isAlive(row))
            body(table->card(row));
    }
}

// What a DesignRespCombined or DesignRespUserRoutine combines: the responses of its DesignRespStructural and
// DesignRespCombined groups and the grid points of its DesignNodes group.
std::vector<std::int32_t> argumentsOf(const std::vector<model::DesignGroup>& groups)
{
    std::vector<std::int32_t> ids;
    for (const model::DesignGroup& group : groups)
    {
        if (group.keyword == "DesignRespStructural" || group.keyword == "DesignRespCombined")
            ids.insert(ids.end(), group.ids.begin(), group.ids.end());
        else if (group.keyword == "DesignNodes")
        {
            for (std::size_t index = 0; index < group.ids.size(); index += 2)
                ids.push_back(group.ids[index]);
        }
    }
    return ids;
}

// designResponsesTable: DesignRespStructural, DesignRespCombined and DesignRespUserRoutine, with the objective the Case
// Control picks.
class DesignResponsesTableQuery final : public QueryBase
{
public:
    DesignResponsesTableQuery() : QueryBase(makeInfo()) {}

    [[nodiscard]] std::shared_ptr<const QueryTable> run(const QueryRun& run) const override
    {
        const model::Model& model = *run.model;
        std::vector<ResponseRow> rows;
        forEachCard<model::DesignRespStructuralTable>(model,
                                                      [&](model::DesignRespStructuralCard card)
                                                      {
                                                          ResponseRow row;
                                                          row.id = card.id;
                                                          row.label = card.entryLabel;
                                                          row.type = card.responseKind;
                                                          row.propertyType = textOf(card.ownerKind);
                                                          row.region = card.regionId;
                                                          row.attributeA = textOf(card.attributeA);
                                                          row.attributeB = textOf(card.attributeB);
                                                          TargetCollector collector;
                                                          model::visitDesignRespStructuralReferences(card, collector);
                                                          row.targets.assign(collector.ids.begin(),
                                                                             collector.ids.end());
                                                          if (attributesAreTargets(card.responseKind))
                                                              for (const model::DesignValue& value : card.attributes)
                                                                  if (value.isInteger())
                                                                      row.targets.push_back(value.integer);
                                                          row.card = "DesignRespStructural";
                                                          rows.push_back(std::move(row));
                                                      });
        forEachCard<model::DesignRespCombinedTable>(model,
                                                    [&](const model::DesignRespCombinedCard& card)
                                                    {
                                                        ResponseRow row;
                                                        row.id = card.id;
                                                        row.label = card.entryLabel;
                                                        row.type = "DesignRespCombined";
                                                        row.region = card.regionId;
                                                        row.targets = argumentsOf(card.groups);
                                                        row.card = "DesignRespCombined";
                                                        row.equation = card.equationId;
                                                        row.function = card.function;
                                                        row.method = card.methodName;
                                                        row.constant1 = card.constant1;
                                                        row.constant2 = card.constant2;
                                                        rows.push_back(std::move(row));
                                                    });
        forEachCard<model::DesignRespUserRoutineTable>(model,
                                                       [&](const model::DesignRespUserRoutineCard& card)
                                                       {
                                                           ResponseRow row;
                                                           row.id = card.id;
                                                           row.label = card.entryLabel;
                                                           row.type = "DesignRespUserRoutine";
                                                           row.region = card.regionId;
                                                           row.targets = argumentsOf(card.groups);
                                                           row.card = "DesignRespUserRoutine";
                                                           row.group = card.groupName;
                                                           row.userType = card.type;
                                                           rows.push_back(std::move(row));
                                                       });
        if (rows.empty())
            return emptyTable(info().defaultColumns());
        std::stable_sort(rows.begin(), rows.end(),
                         [](const ResponseRow& left, const ResponseRow& right) { return left.id < right.id; });

        const DesignCase designCase = readDesignCase(model);
        const std::size_t count = rows.size();
        std::vector<std::int32_t> id(count), region(count);
        std::vector<std::string> label(count), type(count), propertyType(count), attributeA(count), attributeB(count),
            sense(count);
        std::vector<std::uint8_t> propertyValid(count), regionValid(count), aValid(count), bValid(count),
            objective(count), senseValid(count), equationValid(count), functionValid(count), groupValid(count),
            userTypeValid(count);
        std::vector<std::string> responseCard(count), function(count), group(count), userType(count), method(count);
        std::vector<std::uint8_t> methodValid(count), constantValid(count);
        std::vector<double> constant1(count), constant2(count);
        std::vector<std::int32_t> equation(count);
        std::vector<std::int64_t> offsets{0};
        std::vector<std::int32_t> targets;
        for (std::size_t index = 0; index < count; ++index)
        {
            const ResponseRow& row = rows[index];
            id[index] = row.id;
            label[index] = row.label;
            type[index] = row.type;
            propertyType[index] = row.propertyType;
            propertyValid[index] = row.propertyType.empty() ? 0 : 1;
            region[index] = row.region;
            regionValid[index] = row.region > 0 ? 1 : 0;
            attributeA[index] = row.attributeA;
            aValid[index] = row.attributeA.empty() ? 0 : 1;
            attributeB[index] = row.attributeB;
            bValid[index] = row.attributeB.empty() ? 0 : 1;
            targets.insert(targets.end(), row.targets.begin(), row.targets.end());
            offsets.push_back(static_cast<std::int64_t>(targets.size()));
            const bool isObjective = designCase.objective && *designCase.objective == row.id;
            objective[index] = isObjective ? 1 : 0;
            senseValid[index] = isObjective ? 1 : 0;
            sense[index] = designCase.maximise ? "max" : "min";
            responseCard[index] = row.card;
            equation[index] = row.equation;
            equationValid[index] = row.equation != 0 ? 1 : 0;
            function[index] = row.function;
            functionValid[index] = row.function.empty() ? 0 : 1;
            method[index] = row.method;
            methodValid[index] = row.method.empty() ? 0 : 1;
            constant1[index] = row.constant1;
            constant2[index] = row.constant2;
            constantValid[index] = functionValid[index];
            group[index] = row.group;
            groupValid[index] = row.group.empty() ? 0 : 1;
            userType[index] = row.userType;
            userTypeValid[index] = row.userType.empty() ? 0 : 1;
        }
        TableBuilder builder;
        builder.int32("id", std::move(id));
        builder.text("label", label);
        builder.dictionary("responseType", type);
        builder.dictionary("propertyType", propertyType, propertyValid);
        builder.int32("region", std::move(region), std::move(regionValid));
        builder.text("attributeA", attributeA, aValid);
        builder.text("attributeB", attributeB, bValid);
        builder.intList("targets", std::move(offsets), std::move(targets));
        builder.flag("isObjective", objective);
        builder.dictionary("objectiveSense", sense, senseValid);
        builder.dictionary("responseCard", responseCard);
        builder.int32("equationId", std::move(equation), std::move(equationValid));
        builder.dictionary("function", function, std::move(functionValid));
        builder.text("group", group, std::move(groupValid));
        builder.text("userType", userType, std::move(userTypeValid));
        builder.dictionary("method", method, std::move(methodValid));
        std::vector<std::uint8_t> constant2Valid = constantValid;
        builder.real("constant1", std::move(constant1), std::move(constantValid));
        builder.real("constant2", std::move(constant2), std::move(constant2Valid));
        return builder.finish();
    }

private:
    static QueryInfo makeInfo()
    {
        QueryInfo info;
        info.name = "designResponsesTable";
        info.family = "T9";
        info.description =
            "The design responses (DesignRespStructural, DesignRespCombined and DesignRespUserRoutine cards): label, "
            "type of response (the "
            "neutral responseKind word "
            "of a "
            "DesignRespStructural: Displacement, Stress, Weight, ...; DesignRespCombined or DesignRespUserRoutine for "
            "the others), property type "
            "(the "
            "ownerKind of a DesignRespStructural: a neutral card name such as ShellProp, or Elements), region, the "
            "attributes attributeA "
            "and "
            "attributeB of a DesignRespStructural as the deck writes them (null for the others), and what they "
            "measure: the "
            "elements, "
            "grid "
            "points, properties or modes a DesignRespStructural names (the component, attribute1, of a "
            "StabilityDerivative, whose attributes<i> "
            "name no "
            "card), "
            "the "
            "responses and grid points a DesignRespCombined or DesignRespUserRoutine combines. "
            "`isObjective` is true for the response the Case Control DesignObjectiveSelection names, with its "
            "`objectiveSense` (`min` "
            "unless DesignObjectiveSelection(Maximum)). `responseCard` is the card type (DesignRespStructural, "
            "DesignRespCombined or "
            "DesignRespUserRoutine); a "
            "DesignRespCombined "
            "gives its DesignEquation (`equationId`) or its "
            "`function` (Sum, Average, KreisselmeierSteinhauser, ...) with its `method` and its constants 1 and 2 as "
            "the function reads them (`constant1`, `constant2`: the parameter and the scale of "
            "KreisselmeierSteinhauser, the exponent of PNorm), a DesignRespUserRoutine its `group` and `userType`. The "
            "attributes<i> of a "
            "DesignRespStructural and "
            "the "
            "arguments "
            "of a DesignRespCombined and a DesignRespUserRoutine are in `designResponseArgumentsTable`.";
        info.defaultSort = "id";
        ColumnListBuilder columns;
        columns.int32("id").text("label").dictionary("responseType").dictionary("propertyType").int32("region");
        columns.text("attributeA").text("attributeB").intList("targets").flag("isObjective");
        columns.dictionary("objectiveSense").dictionary("responseCard").int32("equationId").dictionary("function");
        columns.text("group").text("userType").dictionary("method").real("constant1").real("constant2");
        info.columnSets.push_back(columns.build());
        return info;
    }
};

} // namespace

void addDesignResponsesTableQuery(NamedQueryRegistry& registry)
{
    registry.add(std::make_unique<DesignResponsesTableQuery>());
}

} // namespace oor::query
