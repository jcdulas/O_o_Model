#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One TimeTemperatureLoad card (SOL 400, nonlinear transient analysis): a time-dependent temperature distribution of
// the form temperature(t) = A(temperature(x)) * F(t), where the spatial distribution A comes from the
// NodeTemperatureLoad, DefaultTemperatureLoad, PlateTemperatureLoad or LineElemTemperatureLoad cards of the same id and
// the time function F is a TableDynamic entry. The grid points that share one time function make up a group (groupId),
// which a TemperatureTimeGroup lists.
//
// Record: TimeTemperatureLoad;id;groupId;tableId
//
// id is a temperature set ID shared with the NodeTemperatureLoad cards and the other load cards (IdSpace::Group,
// category Load): the Case Control TemperatureSelection(TemperatureLoadPart) selects it, as it does a
// NodeTemperatureLoad set, so a TimeTemperatureLoad is found by every selection that finds a NodeTemperatureLoad (and
// TemperatureSelection(InitialTemperature) uses its spatial distribution only). groupId names a TemperatureTimeGroup
// (ReferenceTarget::TemperatureGroup) or is -1, which stands for every grid point in one group and is not a reference.
// tableId is a TableDynamic in the dynamic table space (ReferenceTarget::DynamicTable). All three fields are required.
struct TimeTemperatureLoadCard
{
    // The value of groupId that means every grid point of the model.
    static constexpr base::EntityId ALL_GRID_POINTS = -1;

    base::EntityId id = 0;
    base::EntityId groupId = 0; // a TemperatureTimeGroup ID, or ALL_GRID_POINTS
    base::EntityId tableId = 0;

    [[nodiscard]] bool operator==(const TimeTemperatureLoadCard&) const noexcept = default;
};

} // namespace oor::model
