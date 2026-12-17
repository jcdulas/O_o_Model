#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// One FluidFilledContainer card (SOL 700): the pressure inside a closed volume that holds a fluid and a gas, for
// containers where the motion of the fluid does not matter (loading a bottle from the top, hot filling). The fluid is
// incompressible and the gas above it is ideal and isothermal (p*V constant), or follows the temperature when a table
// of it is given. The pressure is uniform in the volume and varies with time, as for a gas bag.
//
// Record: FluidFilledContainer;id;surfaceId;fluidVolume;atmosphericPressure;temperatureTableId;densityTableId;
//     activationTime
// surfaceId is the ContactElemSurface, ContactBoxRegion, ContactPropertyRegion, ContactMaterialRegion or ContactSegment
// that bounds the volume (its normals are reversed when they have to be). fluidVolume is the volume of fluid and
// atmosphericPressure the atmospheric pressure, from which the constant of the gas law comes. temperatureTableId is a
// TableDynamic of the temperature of the container against time and densityTableId a TableDynamic of the fluid density
// against temperature (the volume of the fluid then follows it; without a temperatureTableId the densityTableId is not
// used). activationTime is the time at which the container is closed: before it the pressure inside is the ambient one.
// It has no default on the format, so a blank one stays blank (None in Python).
//
// The format gives fluidVolume as zero or more in the description and atmosphericPressure as positive; the card reads
// them so.
struct FluidFilledContainerCard
{
    base::EntityId id = 0;
    base::EntityId surfaceId = 0;          // the closed surface
    double fluidVolume = 0.0;              // the volume of fluid, not negative
    double atmosphericPressure = 0.0;      // the atmospheric pressure, greater than zero
    base::EntityId temperatureTableId = 0; // a TableDynamic, 0 when blank
    base::EntityId densityTableId = 0;     // a TableDynamic, 0 when blank
    std::optional<double> activationTime;
};

} // namespace oor::model
