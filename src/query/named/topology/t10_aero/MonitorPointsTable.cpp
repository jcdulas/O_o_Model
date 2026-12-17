#include "AeroQuerySupport.hpp"
#include "oor/model/cards/aero/aeroComponent/AeroComponentTable.hpp"
#include "oor/model/cards/aero/aeroComponentUnion/AeroComponentUnionTable.hpp"
#include "oor/model/cards/aero/aeroLiftingPanel/AeroLiftingPanelTable.hpp"
#include "oor/model/cards/matrices/monitorChordNormalCoeffs/MonitorChordNormalCoeffsTable.hpp"
#include "oor/model/cards/matrices/monitorDisplacement/MonitorDisplacementTable.hpp"
#include "oor/model/cards/matrices/monitorIntegratedLoad/MonitorIntegratedLoadTable.hpp"
#include "oor/model/cards/matrices/monitorNodeForceSum/MonitorNodeForceSumTable.hpp"
#include "oor/query/named/TableBuilder.hpp"
#include "oor/query/named/topology/t10_aero/AeroQueries.hpp"

#include <algorithm>
#include <array>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace oor::query
{

namespace
{

// What a component of the aeroelastic model holds once its lists are read: boxes or grid points by ID, and, for a
// component given by its aerodynamic panels, the panels (every box of each belongs to it). `complete` is false when a
// list the component names does not exist, when a union names a component that does not, or when the component is one
// of an aerodynamic mesh (its elements are not listed here).
struct ResolvedComponent
{
    bool isAerodynamic = false;
    std::set<base::EntityId> ids;
    std::set<base::EntityId> panels;
    bool complete = true;
    bool hasKind = false; // a union of components that are all structural or all aerodynamic
};

void addRuns(const std::optional<aero::IdRuns>& runs, const std::string& what, ResolvedComponent& component)
{
    if (!runs)
    {
        component.complete = false;
        return;
    }
    const std::vector<base::EntityId> ids = runs->expand(what);
    component.ids.insert(ids.begin(), ids.end());
}

// The components of the model by name: the AeroComponent cards, then the AeroComponentUnion cards, which join
// components (or unions defined before them) of one kind.
std::map<std::string, ResolvedComponent> readComponents(const model::Model& model)
{
    std::map<std::string, ResolvedComponent> components;
    for (const model::AeroComponentCard& card : aero::cardsOf<model::AeroComponentTable>(model))
    {
        ResolvedComponent component;
        component.hasKind = true;
        component.isAerodynamic = card.listKind != model::AeroComponentListType::NodeSet;
        const std::string what = "the AeroComponent " + card.name;
        for (const base::EntityId id : card.ids)
        {
            switch (card.listKind)
            {
            case model::AeroComponentListType::AeroPanel:
                component.panels.insert(id);
                break;
            case model::AeroComponentListType::AeroBoxList:
                addRuns(aero::aeroBoxListItems(model, id), what, component);
                break;
            case model::AeroComponentListType::NodeSet:
                addRuns(aero::setMembers(model, id), what, component);
                break;
            case model::AeroComponentListType::ComponentId:
                component.complete = false;
                break;
            }
        }
        components.try_emplace(card.name, std::move(component));
    }
    // A union may name another union: resolved in as many passes as there are unions at most.
    const std::vector<model::AeroComponentUnionCard> unions = aero::cardsOf<model::AeroComponentUnionTable>(model);
    for (std::size_t pass = 0; pass < unions.size(); ++pass)
        for (const model::AeroComponentUnionCard& card : unions)
        {
            if (components.contains(card.name))
                continue;
            const bool hasEveryLabel = std::ranges::all_of(
                card.labels, [&components](const std::string& label) { return components.contains(label); });
            if (!hasEveryLabel && pass + 1 < unions.size())
                continue;
            ResolvedComponent joined;
            for (const std::string& label : card.labels)
            {
                const auto found = components.find(label);
                if (found == components.end())
                {
                    joined.complete = false;
                    continue;
                }
                const ResolvedComponent& part = found->second;
                if (joined.hasKind && joined.isAerodynamic != part.isAerodynamic)
                    joined.complete = false; // a union joins components of one kind
                joined.hasKind = true;
                joined.isAerodynamic = part.isAerodynamic;
                joined.complete = joined.complete && part.complete;
                joined.ids.insert(part.ids.begin(), part.ids.end());
                joined.panels.insert(part.panels.begin(), part.panels.end());
            }
            components.try_emplace(card.name, std::move(joined));
        }
    return components;
}

// The columns of the table, one value a row.
struct Rows
{
    std::vector<std::string> kind, name, label, component, excluded;
    std::vector<std::uint8_t> componentValid, isAerodynamic, isResolved;
    std::vector<std::int32_t> axes, positionFrame, displacementFrame;
    std::vector<double> x, y, z;
    // sampledComponents of a displacement point and momentChordFraction of a strip coefficient point; null on the other
    // rows.
    std::vector<std::int32_t> sampledComponents;
    std::vector<std::uint8_t> sampledValid;
    std::vector<double> momentChordFraction;
    std::vector<std::uint8_t> fractionValid;
    // nodeSetId and elementSetId of a point of grid point forces (elementSetId 0 when blank); null on the other rows.
    std::vector<std::int32_t> nodeSet, elementSet;
    std::vector<std::uint8_t> setValid;
    std::vector<std::int64_t> idOffsets{0}, panelOffsets{0}, elementOffsets{0};
    std::vector<std::int32_t> ids, panels, elements;

    void closeLists()
    {
        idOffsets.push_back(static_cast<std::int64_t>(ids.size()));
        panelOffsets.push_back(static_cast<std::int64_t>(panels.size()));
        elementOffsets.push_back(static_cast<std::int64_t>(elements.size()));
    }
};

// aeroMonitorPointsTable: the monitor points of the model with what they sum.
class MonitorPointsTableQuery final : public QueryBase
{
public:
    MonitorPointsTableQuery() : QueryBase(makeInfo()) {}

    [[nodiscard]] std::shared_ptr<const QueryTable> run(const QueryRun& run) const override
    {
        const model::Model& model = *run.model;
        const std::vector<model::MonitorIntegratedLoadCard> integrated =
            aero::cardsOf<model::MonitorIntegratedLoadTable>(model);
        const std::vector<model::MonitorNodeForceSumCard> summed =
            aero::cardsOf<model::MonitorNodeForceSumTable>(model);
        const std::vector<model::MonitorDisplacementCard> displacements =
            aero::cardsOf<model::MonitorDisplacementTable>(model);
        const std::vector<model::MonitorChordNormalCoeffsCard> strips =
            aero::cardsOf<model::MonitorChordNormalCoeffsTable>(model);
        if (integrated.empty() && summed.empty() && displacements.empty() && strips.empty())
            return emptyTable(info().defaultColumns());
        const std::map<std::string, ResolvedComponent> components = readComponents(model);

        Rows rows;
        for (const model::MonitorIntegratedLoadCard& card : integrated)
        {
            rows.kind.emplace_back("integratedLoad1");
            addPoint(rows, card.name, card.label, card.outputAxes, card.positionFrameId, card.displacementFrameId,
                     {card.xCoord, card.yCoord, card.zCoord});
            addComponent(rows, components, card.component);
            rows.excluded.emplace_back();
            addOptionals(rows, std::nullopt, std::nullopt);
            rows.closeLists();
        }
        for (const model::MonitorNodeForceSumCard& card : summed)
        {
            rows.kind.emplace_back("nodeForceSum3");
            addPoint(rows, card.name, card.label, card.outputAxes, card.positionFrameId, card.displacementFrameId,
                     {card.xCoord, card.yCoord, card.zCoord});
            rows.component.emplace_back();
            rows.componentValid.push_back(0);
            rows.excluded.push_back(card.excluded);
            addOptionals(rows, std::nullopt, std::nullopt, std::pair{card.nodeSetId, card.elementSet});
            rows.isAerodynamic.push_back(0);
            const std::string what = "the MonitorNodeForceSum " + card.name;
            const std::optional<aero::IdRuns> grids = aero::setMembers(model, card.nodeSetId);
            const std::optional<aero::IdRuns> elements =
                card.elementSet != 0 ? aero::setMembers(model, card.elementSet) : std::nullopt;
            rows.isResolved.push_back(grids && (card.elementSet == 0 || elements) ? 1 : 0);
            if (grids)
            {
                const std::vector<base::EntityId> ids = grids->expand(what);
                rows.ids.insert(rows.ids.end(), ids.begin(), ids.end());
            }
            if (elements)
            {
                const std::vector<base::EntityId> ids = elements->expand(what);
                rows.elements.insert(rows.elements.end(), ids.begin(), ids.end());
            }
            rows.closeLists();
        }
        for (const model::MonitorDisplacementCard& card : displacements)
        {
            rows.kind.emplace_back("displacement");
            addPoint(rows, card.name, card.label, card.outputAxes, card.positionFrameId, card.displacementFrameId,
                     {card.xCoord, card.yCoord, card.zCoord});
            addComponent(rows, components, card.component);
            rows.excluded.emplace_back();
            addOptionals(rows, card.sampledComponents, std::nullopt);
            rows.closeLists();
        }
        // The strips of the AeroLiftingPanel panels a card lists, or of every one of them (All).
        std::set<base::EntityId> liftingPanels;
        for (const model::AeroLiftingPanelCard& panel : aero::cardsOf<model::AeroLiftingPanelTable>(model))
            liftingPanels.insert(panel.id);
        for (const model::MonitorChordNormalCoeffsCard& card : strips)
        {
            rows.kind.emplace_back("chordNormalCoeffs");
            addPoint(rows, card.name, card.label, 0, 0, 0, {0.0, 0.0, 0.0});
            rows.component.emplace_back();
            rows.componentValid.push_back(0);
            rows.excluded.emplace_back();
            addOptionals(rows, std::nullopt, card.momentChordFraction);
            rows.isAerodynamic.push_back(1);
            if (card.allStrips)
            {
                rows.panels.insert(rows.panels.end(), liftingPanels.begin(), liftingPanels.end());
                rows.isResolved.push_back(liftingPanels.empty() ? 0 : 1);
            }
            else
            {
                const std::set<base::EntityId> listed(card.aeroPanelIds.begin(), card.aeroPanelIds.end());
                rows.panels.insert(rows.panels.end(), listed.begin(), listed.end());
                const bool isKnown = std::ranges::all_of(
                    listed, [&liftingPanels](base::EntityId id) { return liftingPanels.contains(id); });
                rows.isResolved.push_back(isKnown && !listed.empty() ? 1 : 0);
            }
            rows.closeLists();
        }

        TableBuilder builder;
        builder.dictionary("kind", rows.kind);
        builder.text("name", rows.name);
        builder.text("label", rows.label);
        builder.int32("outputAxes", std::move(rows.axes));
        builder.text("component", rows.component, std::move(rows.componentValid));
        builder.flag("isAerodynamic", rows.isAerodynamic);
        builder.flag("isResolved", rows.isResolved);
        builder.intList("ids", std::move(rows.idOffsets), std::move(rows.ids));
        builder.intList("panelIds", std::move(rows.panelOffsets), std::move(rows.panels));
        builder.intList("elementIds", std::move(rows.elementOffsets), std::move(rows.elements));
        builder.int32("positionFrameId", std::move(rows.positionFrame));
        builder.real("x", std::move(rows.x));
        builder.real("y", std::move(rows.y));
        builder.real("z", std::move(rows.z));
        builder.int32("displacementFrameId", std::move(rows.displacementFrame));
        builder.text("excludedForces", rows.excluded);
        builder.int32("sampledComponents", std::move(rows.sampledComponents), std::move(rows.sampledValid));
        builder.real("momentChordFraction", std::move(rows.momentChordFraction), std::move(rows.fractionValid));
        std::vector<std::uint8_t> elementSetValid = rows.setValid;
        builder.int32("nodeSetId", std::move(rows.nodeSet), std::move(rows.setValid));
        builder.int32("elementSetId", std::move(rows.elementSet), std::move(elementSetValid));
        return builder.finish();
    }

private:
    // The component of an integratedLoad1 or a displacement point: its kind, whether it is resolved, its boxes or grid
    // points and its panels.
    static void addComponent(Rows& rows, const std::map<std::string, ResolvedComponent>& components,
                             const std::string& name)
    {
        const auto found = components.find(name);
        const bool isKnown = found != components.end();
        rows.component.push_back(name);
        rows.componentValid.push_back(1);
        rows.isAerodynamic.push_back(isKnown && found->second.isAerodynamic ? 1 : 0);
        rows.isResolved.push_back(isKnown && found->second.complete ? 1 : 0);
        if (!isKnown)
            return;
        rows.ids.insert(rows.ids.end(), found->second.ids.begin(), found->second.ids.end());
        rows.panels.insert(rows.panels.end(), found->second.panels.begin(), found->second.panels.end());
    }

    // The columns that apply to one kind of point only: null on the others.
    static void addOptionals(Rows& rows, std::optional<std::int32_t> sampledComponents,
                             std::optional<double> momentChordFraction,
                             std::optional<std::pair<base::EntityId, base::EntityId>> sets = std::nullopt)
    {
        rows.sampledComponents.push_back(sampledComponents.value_or(0));
        rows.sampledValid.push_back(sampledComponents ? 1 : 0);
        rows.momentChordFraction.push_back(momentChordFraction.value_or(0.0));
        rows.fractionValid.push_back(momentChordFraction ? 1 : 0);
        rows.nodeSet.push_back(sets ? static_cast<std::int32_t>(sets->first) : 0);
        rows.elementSet.push_back(sets ? static_cast<std::int32_t>(sets->second) : 0);
        rows.setValid.push_back(sets ? 1 : 0);
    }

    static void addPoint(Rows& rows, const std::string& name, const std::string& label, std::int32_t axes,
                         base::EntityId positionFrame, base::EntityId displacementFrame,
                         const std::array<double, 3>& point)
    {
        rows.name.push_back(name);
        rows.label.push_back(label);
        rows.axes.push_back(axes);
        rows.positionFrame.push_back(positionFrame);
        rows.displacementFrame.push_back(displacementFrame);
        rows.x.push_back(point[0]);
        rows.y.push_back(point[1]);
        rows.z.push_back(point[2]);
    }

    static QueryInfo makeInfo()
    {
        QueryInfo info;
        info.name = "aeroMonitorPointsTable";
        info.family = "T10";
        info.description =
            "The monitor points of the model with what each one sums or follows, one row a point: the "
            "MonitorIntegratedLoad cards (`kind` integratedLoad1), the MonitorNodeForceSum cards (nodeForceSum3), "
            "the MonitorDisplacement cards (displacement), then the MonitorChordNormalCoeffs cards "
            "(chordNormalCoeffs), each kind in the order of the deck. `outputAxes` are the components reported "
            "(digits 1 to 6); the point is `x`, `y`, `z` in `positionFrameId`, and the loads or the displacements are "
            "given in `displacementFrameId` (that of the position when the card leaves it blank). An integratedLoad1 "
            "sums its `component`, an AeroComponent or an AeroComponentUnion (the unions expanded): `isAerodynamic` "
            "says whether it is made of boxes or of grid points; `ids` are the boxes of its AeroBoxList cards, or the "
            "grid points of its IdList cards, distinct and in increasing order, and `panelIds` the aerodynamic "
            "panels of a component given by its panels (every box of each belongs to it). A displacement point "
            "follows the motion of its `component`, given the same way, through the components `sampledComponents` "
            "(sampledComponents: digits 1 to 6) of its grid points or boxes. A nodeForceSum3 sums at the grid points "
            "`ids` of "
            "its IdList the forces of the elements `elementIds` of its other IdList (empty when blank), less "
            "what `excludedForces` leaves out; `nodeSetId` and `elementSetId` are these sets (nodeSetId, elementSetId, "
            "0 "
            "when blank). A chordNormalCoeffs point gives the coefficients of the chordwise "
            "strips of the AeroLiftingPanel panels `panelIds` (every one of them for All), the moment about the "
            "fraction `momentChordFraction` of the chord; its point, axes and frames are 0. `isResolved` is false "
            "when a component, a list, a set or a panel the point names does not exist (a panel that is not an "
            "AeroLiftingPanel included), when a union joins boxes with grid points, or when the component is one of "
            "an aerodynamic mesh. `sampledComponents`, `momentChordFraction`, `nodeSetId` and `elementSetId` are null "
            "on the rows they do not apply to.";
        info.defaultSort =
            "(the MonitorIntegratedLoad, MonitorNodeForceSum, MonitorDisplacement, then "
            "MonitorChordNormalCoeffs cards)";
        ColumnListBuilder columns;
        columns.dictionary("kind").text("name").text("label").int32("outputAxes").text("component");
        columns.flag("isAerodynamic").flag("isResolved").intList("ids").intList("panelIds").intList("elementIds");
        columns.int32("positionFrameId").reals("x y z").int32("displacementFrameId").text("excludedForces");
        columns.int32("sampledComponents").real("momentChordFraction").int32("nodeSetId").int32("elementSetId");
        info.columnSets.push_back(columns.build());
        return info;
    }
};

} // namespace

void addAeroMonitorPointsTableQuery(NamedQueryRegistry& registry)
{
    registry.add(std::make_unique<MonitorPointsTableQuery>());
}

} // namespace oor::query
