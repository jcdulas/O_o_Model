#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/thermal/ThermalRuns.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One group of a TemperatureBoundary card: a temperature and the grid points that have it, a single point (first ==
// last) or "first Through last" with an optional "By n".
struct TemperatureBoundaryGroup
{
    double temperature = 0.0;
    ThermalRun grids;

    [[nodiscard]] bool operator==(const TemperatureBoundaryGroup&) const noexcept = default;
};

// One TemperatureBoundary card: the temperature boundary conditions of a heat transfer analysis.
//
// Record: TemperatureBoundary;id;kind;<temperatureGroups: temperatureEntry>
// or with a range: ... temperature1 nodeId1 "Through" nodeId2 "By" increment. kind is Static (blank: constant, selected
// by `SinglePointConstrSelection = id` in the Case Control) or Transient (time varying: a TransientTableLoad or
// TransientFormulaLoad names id as its excitationId, transient analysis only). The groups continue over as many lines
// as needed.
struct TemperatureBoundaryCard
{
    base::EntityId id = 0;
    std::string kind = "Static";
    std::vector<TemperatureBoundaryGroup> groups;
};

} // namespace oor::model
