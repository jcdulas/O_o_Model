#include "oor/analysis/validation/engine/ValidationSupport.hpp"
#include "oor/model/cards/constraints/enforcedMotionConstr/EnforcedMotionConstrTable.hpp"
#include "oor/model/cards/constraints/singlePointConstr/SinglePointConstrTable.hpp"
#include "oor/model/cards/constraints/singlePointConstrList/SinglePointConstrListTable.hpp"
#include "oor/model/cards/constraints/singlePointConstrUnion/SinglePointConstrUnionTable.hpp"
#include "oor/model/cards/nodes/node/NodeTable.hpp"
#include "oor/model/cards/nodes/scalarPoint/ScalarPointTable.hpp"
#include "oor/model/control/case_control/CaseLineages.hpp"
#include "oor/query/named/TableBuilder.hpp"
#include "oor/query/named/common/SetSelection.hpp"
#include "oor/query/named/topology/t8_loads_constraints/LoadConstraintQueries.hpp"

#include <algorithm>
#include <limits>
#include <set>

namespace oor::query
{

namespace
{

constexpr double NOT_A_NUMBER = std::numeric_limits<double>::quiet_NaN();

struct Row
{
    std::int32_t sid = 0;
    bool sidValid = true;
    std::int32_t source = 0;
    const char* card = "SinglePointConstr";
    std::int32_t node = 0;
    std::string dof;
    double enforced = NOT_A_NUMBER;
    double scale = NOT_A_NUMBER; // the factors of the LoadCombination cards an EnforcedMotionConstr was reached through
};

std::string digits(std::int32_t components)
{
    return components != 0 ? std::to_string(components) : std::string();
}

// The IDs of the live points of a table of the node ID space (grid points, scalar points), increasing; none without a
// table.
template <typename TableT>
std::vector<std::int32_t> livePointIds(const TableT* table)
{
    std::vector<std::int32_t> ids;
    if (table == nullptr)
        return ids;
    for (std::uint32_t row = 0; row < table->rows().rowCount(); ++row)
    {
        if (table->rows().isAlive(row))
            ids.push_back(table->idAtRow(row));
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

// singlePointConstrTable: the single point constraints of the sets asked for, SinglePointConstrUnion expanded, with the
// enforced motions and the permanent constraints of the grid points.
class SinglePointConstrTableQuery final : public QueryBase
{
public:
    SinglePointConstrTableQuery() : QueryBase(makeInfo()) {}

    [[nodiscard]] std::shared_ptr<const QueryTable> run(const QueryRun& run) const override
    {
        const model::Model& model = *run.model;
        // the cards of every load set, read once for all the sets
        const analysis::LoadSetIndex loadSetCards(model);
        const bool permanent = run.arguments.boolOr("includePermanent", true);
        // The constraint sets asked for (SinglePointConstrSelection command), else all that SinglePointConstr and
        // SinglePointConstrList cards define (and SinglePointConstrUnion).
        std::set<base::EntityId> sets;
        bool asked = false;
        if (const auto ids = run.arguments.ids("setIds"))
        {
            asked = true;
            for (const std::int64_t id : *ids)
                sets.insert(static_cast<base::EntityId>(id));
        }
        std::set<base::EntityId> loadSets; // the sets of EnforcedMotionConstr cards asked for: they are load sets
        if (const auto numbers = run.arguments.ids("subcases"))
        {
            asked = true;
            const model::CaseControl& caseControl = model.control().caseControl;
            const model::CaseLineages lineages(caseControl);
            for (const model::Subcase* subcase : analysis::analysisSubcases(caseControl))
            {
                if (std::find(numbers->begin(), numbers->end(), subcase->id) == numbers->end())
                    continue;
                if (const auto sid = analysis::effectiveInteger(lineages, *subcase, "SinglePointConstrSelection"))
                    sets.insert(static_cast<base::EntityId>(*sid));
                if (const auto sid = analysis::effectiveInteger(lineages, *subcase, "StaticLoadSelection"))
                    loadSets.insert(static_cast<base::EntityId>(*sid));
            }
        }
        if (!asked)
        {
            analysis::forEachCard<model::SinglePointConstrTable>(
                model, [&](const model::SinglePointConstrCard& card, model::CardLocation) { sets.insert(card.id); });
            analysis::forEachCard<model::SinglePointConstrListTable>(
                model,
                [&](const model::SinglePointConstrListCard& card, model::CardLocation) { sets.insert(card.id); });
            analysis::forEachCard<model::SinglePointConstrUnionTable>(
                model,
                [&](const model::SinglePointConstrUnionCard& card, model::CardLocation) { sets.insert(card.id); });
            // Every load set: an EnforcedMotionConstr is listed under its own set and under each LoadCombination
            // combination that reaches it.
            for (const base::EntityId sid : allLoadSets(model))
                loadSets.insert(sid);
        }
        else if (const auto ids = run.arguments.ids("setIds"))
        {
            for (const std::int64_t id : *ids)
                // a set asked for may be a set of EnforcedMotionConstr cards
                loadSets.insert(static_cast<base::EntityId>(id));
        }
        // The points that exist, for the Through ranges of SinglePointConstrList: the grid points and the scalar
        // points, which share the node ID space. A range names every point in it, of either kind.
        const std::vector<std::int32_t> gridIds = livePointIds(model.findTable<model::NodeTable>());
        const std::vector<std::int32_t> scalarIds = livePointIds(model.findTable<model::ScalarPointTable>());
        const auto pointsOfRange = [](const std::vector<std::int32_t>& ids, const model::NodeRun& range, auto&& visit)
        {
            const auto first = std::lower_bound(ids.begin(), ids.end(), range.first);
            for (auto at = first; at != ids.end() && *at <= range.last; ++at)
                visit(*at);
        };

        std::vector<Row> rows;
        const auto pushGroup = [&](Row base, std::int32_t node, std::int32_t components, double enforced)
        {
            if (node == 0)
                return;
            base.node = node;
            base.dof = digits(components);
            base.enforced = enforced;
            rows.push_back(std::move(base));
        };
        for (const base::EntityId set : sets)
        {
            const std::vector<base::EntityId> members =
                analysis::expandedConstraintSet(model, model::SINGLE_POINT_CONSTR_SELECTION, set);
            analysis::forEachCard<model::SinglePointConstrTable>(
                model,
                [&](const model::SinglePointConstrCard& card, model::CardLocation)
                {
                    if (!std::binary_search(members.begin(), members.end(), card.id))
                        return;
                    Row base;
                    base.sid = set;
                    base.source = card.id;
                    base.card = "SinglePointConstr";
                    pushGroup(base, card.nodes[0], card.components[0], card.enforced[0]);
                    if (card.hasSecondGroup())
                        pushGroup(base, card.nodes[1], card.components[1], card.enforced[1]);
                });
            analysis::forEachCard<model::SinglePointConstrListTable>(
                model,
                [&](const model::SinglePointConstrListCard& card, model::CardLocation)
                {
                    if (!std::binary_search(members.begin(), members.end(), card.id))
                        return;
                    Row base;
                    base.sid = set;
                    base.source = card.id;
                    base.card = "SinglePointConstrList";
                    for (const model::NodeRun& run1 : card.nodes)
                    {
                        if (run1.first == run1.last)
                            pushGroup(base, run1.first, card.components, NOT_A_NUMBER);
                        else
                        {
                            const auto push = [&](std::int32_t point)
                            { pushGroup(base, point, card.components, NOT_A_NUMBER); };
                            pointsOfRange(gridIds, run1, push);
                            // A scalar point has one degree of freedom, named by a blank (or 0) component: a range
                            // with the components of grid points (123456 over the whole model) does not reach the
                            // scalar points that lie in it.
                            if (card.components == 0)
                                pointsOfRange(scalarIds, run1, push);
                        }
                    }
                });
        }
        // The enforced motions of the load sets, LoadCombination cards expanded. in the
        // static solution sequences the StaticLoadSelection command selects the EnforcedMotionConstr set, so a
        // LoadCombination card combines it as any other load set: an EnforcedMotionConstr reached through a
        // LoadCombination is listed under the set asked for, its value multiplied by the factors of the combination
        // (given in `scale`). Unexpanded (expandCombinations=False), each set of EnforcedMotionConstr cards once, its
        // values as given (scale 1).
        const model::EnforcedMotionConstrTable* enforcedMotionConstrCards =
            model.findTable<model::EnforcedMotionConstrTable>();
        const LoadSetListing listing(model, loadSetCards, run.arguments,
                                     std::vector<base::EntityId>(loadSets.begin(), loadSets.end()));
        for (const base::EntityId set : listing.sets())
        {
            if (enforcedMotionConstrCards == nullptr)
                break;
            for (const analysis::ElementaryLoad& load :
                 listing.loadsOf(set, sortedTypesOf<model::EnforcedMotionConstrTable>()))
            {
                if (load.kind != analysis::LoadKind::EnforcedMotion)
                    continue;
                const model::EnforcedMotionConstrCard card = enforcedMotionConstrCards->card(load.card.row);
                Row base;
                base.sid = set;
                base.source = load.sourceSid;
                base.card = "EnforcedMotionConstr";
                base.scale = load.scale;
                pushGroup(base, card.nodes[0], card.components[0], load.scale * card.enforced[0]);
                if (card.hasSecondGroup())
                    pushGroup(base, card.nodes[1], card.components[1], load.scale * card.enforced[1]);
            }
        }
        if (permanent)
        {
            if (const model::NodeTable* grids = model.findTable<model::NodeTable>())
            {
                for (std::uint32_t row = 0; row < grids->rows().rowCount(); ++row)
                {
                    if (!grids->rows().isAlive(row) || grids->permanentConstraints(row) == 0)
                        continue;
                    Row base;
                    base.sidValid = false;
                    base.card = "gridPs"; // the permanent constraints (permanentConstraints) of a grid point: no card
                                          // type of its own
                    pushGroup(base, grids->idAtRow(row), grids->permanentConstraints(row), NOT_A_NUMBER);
                }
            }
        }
        // By set (the permanent constraints last), in the order the cards were found.
        std::stable_sort(rows.begin(), rows.end(),
                         [](const Row& left, const Row& right)
                         {
                             if (left.sidValid != right.sidValid)
                                 return left.sidValid;
                             return left.sid < right.sid;
                         });
        std::vector<std::int32_t> sid;
        std::vector<std::uint8_t> sidValid;
        std::vector<std::int32_t> source;
        std::vector<std::uint8_t> sourceValid;
        std::vector<std::string> card;
        std::vector<std::int32_t> node;
        std::vector<std::string> dof;
        std::vector<double> enforced;
        std::vector<double> scale;
        for (const Row& row : rows)
        {
            sid.push_back(row.sid);
            sidValid.push_back(row.sidValid ? 1 : 0);
            source.push_back(row.source);
            sourceValid.push_back(row.sidValid ? 1 : 0);
            card.emplace_back(row.card);
            node.push_back(row.node);
            dof.push_back(row.dof);
            enforced.push_back(row.enforced);
            scale.push_back(row.scale);
        }
        TableBuilder builder;
        builder.int32("setId", std::move(sid), std::move(sidValid));
        builder.int32("sourceSetId", std::move(source), std::move(sourceValid));
        builder.dictionary("card", card);
        builder.int32("nodeId", std::move(node));
        builder.text("dof", dof);
        builder.real("enforced", std::move(enforced));
        builder.real("scale", std::move(scale));
        return builder.finish();
    }

private:
    static QueryInfo makeInfo()
    {
        QueryInfo info;
        info.name = "singlePointConstrTable";
        info.family = "T8";
        info.description =
            "The single point constraints of the sets asked for, SinglePointConstrUnion expanded: setId is the set "
            "asked for, "
            "sourceSetId "
            "the set "
            "of the card, card the card type: SinglePointConstr (a SinglePointConstr), SinglePointConstrList (a "
            "SinglePointConstrList, a Through range "
            "gives the grid points of the model in it, and with blank components its scalar points), "
            "EnforcedMotionConstr (an EnforcedMotionConstr, the enforced "
            "motions of the load sets asked for, LoadCombination cards expanded: they count as loads) and "
            "gridPs (the PS "
            "field: the "
            "permanent constraints of the "
            "grid "
            "points, `includePermanent`, with a null setId: they apply to every set), nodeId the grid point, dof the "
            "constrained "
            "components as text, enforced the value of the enforced motion (null for SinglePointConstrList and gridPs; "
            "for an EnforcedMotionConstr "
            "the value times scale) and scale the product of the factors of the LoadCombination cards an "
            "EnforcedMotionConstr was "
            "reached "
            "through (null for the other cards). setIds and "
            "subcases name "
            "the sets (a subcase selects the SinglePointConstrSelection set and the StaticLoadSelection set its "
            "commands name); with neither, every set. "
            "expandCombinations=False lists the EnforcedMotionConstr cards of each load set once, under their own set "
            "with the "
            "scale 1, a LoadCombination replaced by the sets it reaches (loadCombinationsTable "
            "gives the factors).";
        info.parameters = {parameter("setIds", ParameterKind::IdList, "None", "the constraint sets to list"),
                           parameter("subcases", ParameterKind::IdList, "None", "the sets these subcases select"),
                           parameter("includePermanent", ParameterKind::Bool, "True", "add the PS of the grid points"),
                           expandCombinationsParameter()};
        info.defaultSort = "setId (then the order of the cards)";
        ColumnListBuilder columns;
        columns.int32("setId")
            .int32("sourceSetId")
            .dictionary("card")
            .int32("nodeId")
            .text("dof")
            .real("enforced")
            .real("scale");
        info.columnSets.push_back(columns.build());
        return info;
    }
};

} // namespace

void addSinglePointConstrTableQuery(NamedQueryRegistry& registry)
{
    registry.add(std::make_unique<SinglePointConstrTableQuery>());
}

} // namespace oor::query
