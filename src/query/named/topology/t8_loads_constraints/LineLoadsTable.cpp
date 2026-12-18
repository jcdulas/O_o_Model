#include "oor/model/cards/loads/beamDistributedLoad/BeamDistributedLoadTable.hpp"
#include "oor/query/named/TableBuilder.hpp"
#include "oor/query/named/common/SetSelection.hpp"
#include "oor/query/named/topology/t8_loads_constraints/LoadConstraintQueries.hpp"

#include <algorithm>

namespace oor::query
{

namespace
{

// lineLoadsTable: the distributed loads on bars and beams (BeamDistributedLoad).
class LineLoadsTableQuery final : public QueryBase
{
public:
    LineLoadsTableQuery() : QueryBase(makeInfo()) {}

    [[nodiscard]] std::shared_ptr<const QueryTable> run(const QueryRun& run) const override
    {
        const model::Model& model = *run.model;
        // the cards of every load set, read once for all the sets
        const analysis::LoadSetIndex loadSets(model);
        // a model with no BeamDistributedLoad has no line load: nothing to expand
        if (!loadSets.hasType(model::typeIndexOf<model::BeamDistributedLoadTable>()))
            return emptyTable(info().defaultColumns());
        const LoadSetListing listing(
            model, loadSets, run.arguments,
            askedSets(model, run.arguments, model::LOAD_SELECTION).value_or(allLoadSets(model)));
        const auto only = sortedIds(run.arguments.ids("elementIds"));
        std::vector<std::int32_t> sid;
        std::vector<std::string> card;
        std::vector<std::int32_t> eid;
        std::vector<std::string> loadType;
        std::vector<std::string> scaleType;
        std::array<std::vector<double>, 4> values;
        std::vector<double> scale;
        std::vector<std::uint8_t> concentrated;
        for (const base::EntityId set : listing.sets())
        {
            for (const analysis::ElementaryLoad& load :
                 listing.loadsOf(set, sortedTypesOf<model::BeamDistributedLoadTable>()))
            {
                if (load.card.table != model::typeIndexOf<model::BeamDistributedLoadTable>())
                    continue;
                const model::BeamDistributedLoadCard data =
                    static_cast<const model::BeamDistributedLoadTable&>(*model.findTable(load.card.table))
                        .card(load.card.row);
                if (only && !std::binary_search(only->begin(), only->end(), static_cast<std::int64_t>(data.elemId)))
                    continue;
                sid.push_back(set);
                card.emplace_back(model::BeamDistributedLoadTable::NAME);
                eid.push_back(data.elemId);
                loadType.emplace_back(model::BeamDistributedLoadFormat::typeName(data.kind));
                scaleType.emplace_back(model::BeamDistributedLoadFormat::scaleName(data.scaleFactor));
                values[0].push_back(data.xCoord1);
                values[1].push_back(data.pressure1);
                values[2].push_back(data.xCoord2);
                values[3].push_back(data.effectiveP2()); // a blank P2 is P1: a uniform load (BeamDistributedLoadCard)
                scale.push_back(load.scale);
                concentrated.push_back(data.isConcentrated() ? 1 : 0);
            }
        }
        TableBuilder builder;
        builder.int32("setId", std::move(sid));
        builder.dictionary("card", card);
        builder.int32("elementId", std::move(eid));
        builder.dictionary("loadType", loadType);
        builder.dictionary("scaleType", scaleType);
        static const char* const NAMES[4] = {"x1", "p1", "x2", "p2"};
        for (std::size_t item = 0; item < 4; ++item)
            builder.real(NAMES[item], std::move(values[item]));
        builder.real("scale", std::move(scale));
        builder.flag("isConcentrated", concentrated);
        return builder.finish();
    }

private:
    static QueryInfo makeInfo()
    {
        QueryInfo info;
        info.name = "lineLoadsTable";
        info.family = "T8";
        info.description =
            "The distributed loads on bars and beams (BeamDistributedLoad) of the sets asked for, LoadCombination "
            "combinations "
            "expanded: the "
            "element, "
            "the load type (ForceX ForceY ForceZ ForceXAlongLength ForceYAlongLength ForceZAlongLength MomentX MomentY "
            "MomentZ MomentXAlongLength MomentYAlongLength MomentZAlongLength: F force, M moment, the axis in the "
            "basic "
            "system, E at "
            "the end the element system), the scale type (ActualLength, FractionalLength, ProjectedLength, "
            "FractionalProjectedLength), the positions x1 and x2 and the loads "
            "p1 and "
            "p2 as the loads are made with them (a concentrated load has x2 = x1; a blank pressure2 is pressure1, a "
            "uniform "
            "load), "
            "`scale`, the product of the LoadCombination factors, and isConcentrated (xCoord2 blank or "
            "equal "
            "to xCoord1: a load pressure1 at xCoord1). "
            "setIds and subcases name the sets (a subcase selects the one its StaticLoadSelection command names); "
            "with neither, every load set. "
            "expandCombinations=False leaves the LoadCombination cards unexpanded: each load set once, "
            "its own cards (setId the set of the card, scale 1), a combination asked for replaced by the sets it "
            "reaches; loadCombinationsTable gives its factors, and the rows of a set times its combinedFactor "
            "are the expanded rows of the combination that reaches it once, to the bit.";
        info.parameters = {parameter("setIds", ParameterKind::IdList, "None", "the load sets"),
                           parameter("subcases", ParameterKind::IdList, "None", "the sets these subcases select"),
                           parameter("elementIds", ParameterKind::IdList, "None", "keep these elements"),
                           expandCombinationsParameter()};
        info.defaultSort = "setId (then the order of the cards)";
        ColumnListBuilder columns;
        columns.int32("setId").dictionary("card").int32("elementId").dictionary("loadType").dictionary("scaleType");
        columns.reals("x1 p1 x2 p2 scale").flag("isConcentrated");
        info.columnSets.push_back(columns.build());
        return info;
    }
};

} // namespace

void addLineLoadsTableQuery(NamedQueryRegistry& registry)
{
    registry.add(std::make_unique<LineLoadsTableQuery>());
}

} // namespace oor::query
