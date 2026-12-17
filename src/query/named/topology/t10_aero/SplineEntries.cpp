#include "SplineEntries.hpp"

#include "AeroQuerySupport.hpp"
#include "oor/model/cards/aero/aeroBeamSpline/AeroBeamSplineTable.hpp"
#include "oor/model/cards/aero/aeroBeamSplineBoxList/AeroBeamSplineBoxListTable.hpp"
#include "oor/model/cards/aero/aeroFiniteBeamSpline/AeroFiniteBeamSplineTable.hpp"
#include "oor/model/cards/aero/aeroFiniteSurfaceSpline/AeroFiniteSurfaceSplineTable.hpp"
#include "oor/model/cards/aero/aeroRigidSpline/AeroRigidSplineTable.hpp"
#include "oor/model/cards/aero/aeroSplineEquation/AeroSplineEquationTable.hpp"
#include "oor/model/cards/aero/aeroSurfaceSpline/AeroSurfaceSplineTable.hpp"
#include "oor/model/cards/aero/aeroSurfaceSplineBoxList/AeroSurfaceSplineBoxListTable.hpp"
#include "oor/model/cards/aero/aeroUserSpline/AeroUserSplineTable.hpp"

#include <algorithm>
#include <set>

namespace oor::query::aero
{

namespace
{

std::string_view usageWord(model::SplineUsage usage)
{
    return model::SPLINE_USAGE_WORDS[static_cast<std::size_t>(usage)];
}

void addSurfaceSplines1(const model::Model& model, std::vector<SplineEntry>& entries)
{
    for (const model::AeroSurfaceSplineCard& card : cardsOf<model::AeroSurfaceSplineTable>(model))
    {
        SplineEntry entry;
        entry.eid = card.id;
        entry.type = "AeroSurfaceSpline";
        entry.aeroPanel = card.aeroPanelId;
        entry.setg = card.nodeSetId;
        entry.boxRange = std::pair{card.firstBox, card.lastBox};
        entry.dz = card.linearFlexibility;
        entry.method = model::AERO_SURFACE_SPLINE_METHOD_WORDS[static_cast<std::size_t>(card.method)];
        entry.usage = usageWord(card.usage);
        entries.push_back(std::move(entry));
    }
}

void addBeamSplines2(const model::Model& model, std::vector<SplineEntry>& entries)
{
    for (const model::AeroBeamSplineCard& card : cardsOf<model::AeroBeamSplineTable>(model))
    {
        SplineEntry entry;
        entry.eid = card.id;
        entry.type = "AeroBeamSpline";
        entry.aeroPanel = card.aeroPanelId;
        entry.setg = card.nodeSetId;
        entry.boxRange = std::pair{card.firstBox, card.lastBox};
        entry.dz = card.linearFlexibility;
        entry.usage = usageWord(card.usage);
        entries.push_back(std::move(entry));
    }
}

// An AeroSplineEquation ties one component of one box to structural degrees of freedom: its structural points are the
// nodes of its terms, listed on the card.
void addSplineEquations3(const model::Model& model, std::vector<SplineEntry>& entries)
{
    for (const model::AeroSplineEquationCard& card : cardsOf<model::AeroSplineEquationTable>(model))
    {
        SplineEntry entry;
        entry.eid = card.id;
        entry.type = "AeroSplineEquation";
        entry.aeroPanel = card.aeroPanelId;
        entry.boxRange = std::pair{card.boxId, card.boxId};
        entry.usage = usageWord(card.usage);
        entry.hasPointList = true;
        const std::set<base::EntityId> distinct = [&]
        {
            std::set<base::EntityId> points;
            for (const model::AeroSplineEquationPoint& point : card.points)
                points.insert(point.node);
            return points;
        }();
        entry.points.assign(distinct.begin(), distinct.end());
        entries.push_back(std::move(entry));
    }
}

void addSurfaceSplines4(const model::Model& model, std::vector<SplineEntry>& entries)
{
    for (const model::AeroSurfaceSplineBoxListCard& card : cardsOf<model::AeroSurfaceSplineBoxListTable>(model))
    {
        SplineEntry entry;
        entry.eid = card.id;
        entry.type = "AeroSurfaceSplineBoxList";
        entry.aeroPanel = card.aeroPanelId;
        entry.aeroBoxList = card.aeroBoxListId;
        entry.setg = card.nodeSetId;
        entry.dz = card.linearFlexibility;
        entry.method = model::AERO_SURFACE_SPLINE_BOX_LIST_METHOD_WORDS[static_cast<std::size_t>(card.method)];
        entry.usage = usageWord(card.usage);
        entries.push_back(std::move(entry));
    }
}

void addBeamSplines5(const model::Model& model, std::vector<SplineEntry>& entries)
{
    for (const model::AeroBeamSplineBoxListCard& card : cardsOf<model::AeroBeamSplineBoxListTable>(model))
    {
        SplineEntry entry;
        entry.eid = card.id;
        entry.type = "AeroBeamSplineBoxList";
        entry.aeroPanel = card.aeroPanelId;
        entry.aeroBoxList = card.aeroBoxListId;
        entry.setg = card.nodeSetId;
        entry.dz = card.linearFlexibility;
        entry.method = model::AERO_BEAM_SPLINE_BOX_LIST_METHOD_WORDS[static_cast<std::size_t>(card.method)];
        entry.usage = usageWord(card.usage);
        entries.push_back(std::move(entry));
    }
}

void addFiniteSurfaceSplines6(const model::Model& model, std::vector<SplineEntry>& entries)
{
    for (const model::AeroFiniteSurfaceSplineCard& card : cardsOf<model::AeroFiniteSurfaceSplineTable>(model))
    {
        SplineEntry entry;
        entry.eid = card.id;
        entry.type = "AeroFiniteSurfaceSpline";
        entry.aeroPanel = card.aeroPanelId;
        entry.aeroBoxList = card.aeroBoxListId;
        entry.setg = card.nodeSetId;
        entry.dz = card.linearFlexibility;
        entry.method = model::AERO_FINITE_SURFACE_SPLINE_METHOD_WORDS[static_cast<std::size_t>(card.method)];
        entry.usage = usageWord(card.usage);
        entries.push_back(std::move(entry));
    }
}

void addFiniteBeamSplines7(const model::Model& model, std::vector<SplineEntry>& entries)
{
    for (const model::AeroFiniteBeamSplineCard& card : cardsOf<model::AeroFiniteBeamSplineTable>(model))
    {
        SplineEntry entry;
        entry.eid = card.id;
        entry.type = "AeroFiniteBeamSpline";
        entry.aeroPanel = card.aeroPanelId;
        entry.aeroBoxList = card.aeroBoxListId;
        entry.setg = card.nodeSetId;
        entry.dz = card.linearFlexibility;
        entry.method = model::AERO_FINITE_BEAM_SPLINE_METHOD_WORDS[static_cast<std::size_t>(card.method)];
        entry.usage = usageWord(card.usage);
        entries.push_back(std::move(entry));
    }
}

// An AeroUserSpline is evaluated by a program of the user: it has no aerodynamic panel or body, no SetDefinition and no
// flexibility, only the AeroBoxList the program reads (optional) and the components it joins, which are named by
// AeroComponent cards.
void addUserSplines(const model::Model& model, std::vector<SplineEntry>& entries)
{
    for (const model::AeroUserSplineCard& card : cardsOf<model::AeroUserSplineTable>(model))
    {
        SplineEntry entry;
        entry.eid = card.id;
        entry.type = "AeroUserSpline";
        entry.aeroBoxList = card.aeroBoxListId;
        entry.usage = usageWord(card.usage);
        entries.push_back(std::move(entry));
    }
}

// An AeroRigidSpline moves the boxes of its AeroBoxList as a rigid body held by the degrees of freedom it lists: its
// structural points are the grid points of those, listed on the card.
void addRigidSplines(const model::Model& model, std::vector<SplineEntry>& entries)
{
    for (const model::AeroRigidSplineCard& card : cardsOf<model::AeroRigidSplineTable>(model))
    {
        SplineEntry entry;
        entry.eid = card.id;
        entry.type = "AeroRigidSpline";
        entry.aeroPanel = card.aeroPanelId;
        entry.aeroBoxList = card.aeroBoxListId;
        entry.usage = usageWord(card.usage);
        entry.hasPointList = true;
        std::set<base::EntityId> distinct;
        for (const model::DofPair& dof : card.dofs)
            distinct.insert(dof.node);
        entry.points.assign(distinct.begin(), distinct.end());
        entries.push_back(std::move(entry));
    }
}

} // namespace

std::vector<SplineEntry> readSplines(const model::Model& model)
{
    std::vector<SplineEntry> entries;
    addSurfaceSplines1(model, entries);
    addBeamSplines2(model, entries);
    addSplineEquations3(model, entries);
    addSurfaceSplines4(model, entries);
    addBeamSplines5(model, entries);
    addFiniteSurfaceSplines6(model, entries);
    addFiniteBeamSplines7(model, entries);
    addUserSplines(model, entries);
    addRigidSplines(model, entries);
    std::ranges::stable_sort(entries, {}, &SplineEntry::eid);
    return entries;
}

} // namespace oor::query::aero
