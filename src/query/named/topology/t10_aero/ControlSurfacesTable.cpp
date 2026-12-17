#include "AeroQuerySupport.hpp"
#include "oor/model/cards/aero/aeroControlSurface/AeroControlSurfaceTable.hpp"
#include "oor/model/cards/aero/aeroControlSurfaceNodes/AeroControlSurfaceNodesTable.hpp"
#include "oor/query/named/TableBuilder.hpp"
#include "oor/query/named/topology/t10_aero/AeroQueries.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <limits>
#include <optional>
#include <string>
#include <vector>

namespace oor::query
{

namespace
{

constexpr double NOT_A_NUMBER = std::numeric_limits<double>::quiet_NaN();

// The boxes a control surface moves: the items of its one or two AeroBoxList cards. `complete` is false when a list the
// card names does not exist, so that the count is not given as if the surface had fewer boxes.
struct SurfaceBoxes
{
    aero::IdRuns items;
    bool complete = true;
};

SurfaceBoxes boxesOf(const model::Model& model, const model::AeroControlSurfaceCard& card)
{
    SurfaceBoxes boxes;
    for (const base::EntityId list : {card.boxListId1, card.boxListId2})
    {
        if (list == 0)
            continue;
        if (const std::optional<aero::IdRuns> items = aero::aeroBoxListItems(model, list))
            boxes.items = boxes.items.united(*items);
        else
            boxes.complete = false;
    }
    return boxes;
}

// The structural grid points of the two components of a control surface: the IdList nodeSetId1 and nodeSetId2 of the
// AeroControlSurfaceNodes cards whose label is the surface's (compared without regard to the case; several cards
// join), and the list of each component that the first of these cards names (0: none). `complete` is false when a
// list a card names does not exist.
struct SurfaceNodes
{
    std::array<aero::IdRuns, 2> components;
    std::array<base::EntityId, 2> firstLists{0, 0};
    bool complete = true;
};

std::string upperCase(std::string text)
{
    std::ranges::transform(text, text.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return text;
}

SurfaceNodes nodesOf(const model::Model& model, const std::vector<model::AeroControlSurfaceNodesCard>& cards,
                     const std::string& label)
{
    SurfaceNodes nodes;
    const std::string wanted = upperCase(label);
    for (const model::AeroControlSurfaceNodesCard& card : cards)
    {
        if (upperCase(card.label) != wanted)
            continue;
        const std::array<base::EntityId, 2> lists{card.nodeSetId1, card.nodeSetId2};
        for (std::size_t component = 0; component < lists.size(); ++component)
        {
            if (lists[component] == 0)
                continue;
            if (nodes.firstLists[component] == 0)
                nodes.firstLists[component] = lists[component];
            if (const std::optional<aero::IdRuns> members = aero::setMembers(model, lists[component]))
                nodes.components[component] = nodes.components[component].united(*members);
            else
                nodes.complete = false;
        }
    }
    return nodes;
}

// controlSurfacesTable: the AeroControlSurface cards with the boxes of their AeroBoxList cards.
class ControlSurfacesTableQuery final : public QueryBase
{
public:
    ControlSurfacesTableQuery() : QueryBase(makeInfo()) {}

    [[nodiscard]] std::shared_ptr<const QueryTable> run(const QueryRun& run) const override
    {
        const model::Model& model = *run.model;
        std::vector<model::AeroControlSurfaceCard> cards = aero::cardsOf<model::AeroControlSurfaceTable>(model);
        if (cards.empty())
            return emptyTable(info().defaultColumns());
        std::ranges::stable_sort(cards, {}, &model::AeroControlSurfaceCard::id);

        const std::size_t count = cards.size();
        std::vector<std::int32_t> id(count), cid1(count), alid1(count), cid2(count), alid2(count);
        std::vector<std::int32_t> lowerTable(count), upperTable(count);
        std::vector<std::uint8_t> secondValid(count), linear(count), lowerTableValid(count), upperTableValid(count);
        std::vector<std::string> label(count);
        std::vector<double> effectiveness(count), chord(count), area(count), lowerPosition(count), upperPosition(count),
            lowerMoment(count), upperMoment(count);
        std::vector<std::int64_t> boxCount(count), boxOffsets{0};
        std::vector<std::uint8_t> boxCountValid(count);
        std::vector<std::int32_t> boxes;
        const std::vector<model::AeroControlSurfaceNodesCard> nodeCards =
            aero::cardsOf<model::AeroControlSurfaceNodesTable>(model);
        std::array<std::vector<std::int64_t>, 2> nodeOffsets{{{0}, {0}}};
        std::array<std::vector<std::int32_t>, 2> nodes;
        std::vector<std::int64_t> nodeCount(count);
        std::vector<std::uint8_t> nodeCountValid(count);
        std::array<std::vector<std::int32_t>, 2> nodeLists{std::vector<std::int32_t>(count),
                                                           std::vector<std::int32_t>(count)};
        std::array<std::vector<std::uint8_t>, 2> nodeListValid{std::vector<std::uint8_t>(count),
                                                               std::vector<std::uint8_t>(count)};
        for (std::size_t row = 0; row < count; ++row)
        {
            const model::AeroControlSurfaceCard& card = cards[row];
            id[row] = card.id;
            label[row] = card.label;
            cid1[row] = card.frameId1;
            alid1[row] = card.boxListId1;
            cid2[row] = card.frameId2;
            alid2[row] = card.boxListId2;
            secondValid[row] = card.boxListId2 != 0 ? 1 : 0;
            effectiveness[row] = card.effectiveness;
            linear[row] = card.linearDownwash == model::AeroControlSurfaceDownwash::Computed ? 1 : 0;
            chord[row] = card.referenceChord;
            area[row] = card.referenceArea;
            // a limit that a table gives (lowerLimitTableId, upperLimitTableId) is a function of the dynamic pressure,
            // not a number
            lowerPosition[row] = card.lowerLimitTableId != 0 ? NOT_A_NUMBER : card.deflectionLowerLimit;
            upperPosition[row] = card.upperLimitTableId != 0 ? NOT_A_NUMBER : card.deflectionUpperLimit;
            lowerTable[row] = card.lowerLimitTableId;
            upperTable[row] = card.upperLimitTableId;
            lowerTableValid[row] = card.lowerLimitTableId != 0 ? 1 : 0;
            upperTableValid[row] = card.upperLimitTableId != 0 ? 1 : 0;
            lowerMoment[row] = card.hingeMomentLowerLimit.value_or(NOT_A_NUMBER);
            upperMoment[row] = card.hingeMomentUpperLimit.value_or(NOT_A_NUMBER);
            const SurfaceBoxes surfaceBoxes = boxesOf(model, card);
            const std::vector<base::EntityId> ids = surfaceBoxes.items.expand("the AeroControlSurface " +
                                                                              std::to_string(card.id));
            boxes.insert(boxes.end(), ids.begin(), ids.end());
            boxOffsets.push_back(static_cast<std::int64_t>(boxes.size()));
            boxCount[row] = surfaceBoxes.items.count();
            boxCountValid[row] = surfaceBoxes.complete ? 1 : 0;
            const SurfaceNodes surfaceNodes = nodesOf(model, nodeCards, card.label);
            const std::string what = "the AeroControlSurfaceNodes of " + card.label;
            for (std::size_t component = 0; component < nodes.size(); ++component)
            {
                const std::vector<base::EntityId> ids = surfaceNodes.components[component].expand(what);
                nodes[component].insert(nodes[component].end(), ids.begin(), ids.end());
                nodeOffsets[component].push_back(static_cast<std::int64_t>(nodes[component].size()));
                nodeLists[component][row] = surfaceNodes.firstLists[component];
                nodeListValid[component][row] = surfaceNodes.firstLists[component] != 0 ? 1 : 0;
            }
            nodeCount[row] = surfaceNodes.components[0].united(surfaceNodes.components[1]).count();
            nodeCountValid[row] = surfaceNodes.complete ? 1 : 0;
        }
        TableBuilder builder;
        builder.int32("id", std::move(id));
        builder.text("label", label);
        builder.int32("frameId1", std::move(cid1));
        builder.int32("aeroListId1", std::move(alid1));
        builder.int32("frameId2", std::move(cid2), secondValid);
        builder.int32("aeroListId2", std::move(alid2), secondValid);
        builder.real("effectiveness", std::move(effectiveness));
        builder.flag("isLinear", linear);
        builder.real("refChord", std::move(chord));
        builder.real("refArea", std::move(area));
        builder.real("positionLower", std::move(lowerPosition));
        builder.real("positionUpper", std::move(upperPosition));
        builder.int32("positionLowerTableId", std::move(lowerTable), std::move(lowerTableValid));
        builder.int32("positionUpperTableId", std::move(upperTable), std::move(upperTableValid));
        builder.real("hingeMomentLower", std::move(lowerMoment));
        builder.real("hingeMomentUpper", std::move(upperMoment));
        builder.int64("boxCount", std::move(boxCount), std::move(boxCountValid));
        builder.intList("boxes", std::move(boxOffsets), std::move(boxes));
        builder.int64("structureNodeCount", std::move(nodeCount), std::move(nodeCountValid));
        builder.intList("structureNodes1", std::move(nodeOffsets[0]), std::move(nodes[0]));
        builder.intList("structureNodes2", std::move(nodeOffsets[1]), std::move(nodes[1]));
        builder.int32("structureSetId1", std::move(nodeLists[0]), std::move(nodeListValid[0]));
        builder.int32("structureSetId2", std::move(nodeLists[1]), std::move(nodeListValid[1]));
        return builder.finish();
    }

private:
    static QueryInfo makeInfo()
    {
        QueryInfo info;
        info.name = "controlSurfacesTable";
        info.family = "T10";
        info.description =
            "The control surfaces (AeroControlSurface cards), one row for each. `isLinear` is "
            "true for "
            "downwashLinearity Linear "
            "(the default) and false for NoLinearDownwash, `refChord` and `refArea` are the reference values of the "
            "hinge moment. `positionLower` "
            "and "
            "`positionUpper` are the deflection limits in radians (null when a TableDynamic gives the "
            "limit "
            "as a function of the dynamic pressure), `positionLowerTableId` and `positionUpperTableId` the IDs of "
            "those "
            "tables (null: no table), `hingeMomentLower` and `hingeMomentUpper` the hinge moment limits "
            "(null: no limit). `frameId2` and `aeroListId2` are null for a surface with one component. `boxes` are the "
            "distinct "
            "items of the AeroBoxList cards boxListId1 and boxListId2 in increasing order and `boxCount` their number "
            "(null when "
            "a "
            "list the card names does not exist). `structureNodes1` and `structureNodes2` are the structural grid "
            "points of the first and of the second component, the members of nodeSetId1 and nodeSetId2 of the "
            "AeroControlSurfaceNodes cards whose label is the surface's (compared without regard to the case), "
            "distinct "
            "and in increasing order, empty without such a card; `structureNodeCount` is the number of distinct grid "
            "points of both (null when a list such a card names does not exist). `structureSetId1` and "
            "`structureSetId2` are the nodeSetId1 and nodeSetId2 of the first such card that names one (null: none).";
        info.defaultSort = "id";
        ColumnListBuilder columns;
        columns.int32("id").text("label").int32("frameId1").int32("aeroListId1").int32("frameId2").int32("aeroListId2");
        columns.real("effectiveness").flag("isLinear").reals("refChord refArea positionLower positionUpper");
        columns.int32("positionLowerTableId").int32("positionUpperTableId");
        columns.reals("hingeMomentLower hingeMomentUpper").int64("boxCount").intList("boxes");
        columns.int64("structureNodeCount").intList("structureNodes1").intList("structureNodes2");
        columns.int32("structureSetId1").int32("structureSetId2");
        info.columnSets.push_back(columns.build());
        return info;
    }
};

} // namespace

void addControlSurfacesTableQuery(NamedQueryRegistry& registry)
{
    registry.add(std::make_unique<ControlSurfacesTableQuery>());
}

} // namespace oor::query
