#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"
#include "oor/model/cards/explicit/ExplicitSupport.hpp"

#include <cstdint>

namespace oor::model
{

// The four quantities of a PorousTimeFlowBoundary that are an Element value (the value of the Euler element the surface
// cuts), a Constant or a Table of time (a TableDynamic). Each has a keyword field and a value field. A blank keyword
// means Element, the default for the velocity; for the other three the format gives no default, but says that a missing
// value comes from the adjacent Euler element, which is what Element means.
inline constexpr std::uint8_t POROUS_TIME_FLOW_ALL_SOURCES = static_cast<std::uint8_t>(
    sourceBit(ValueSource::Element) | sourceBit(ValueSource::Constant) | sourceBit(ValueSource::Table));

inline constexpr SourcedValueLayout POROUS_TIME_FLOW_VELOCITY_LAYOUT{
    9, 10, "velocitySource", "velocity", POROUS_TIME_FLOW_ALL_SOURCES, ValueSource::Element, 0.0};
inline constexpr SourcedValueLayout POROUS_TIME_FLOW_PRESSURE_LAYOUT{
    11, 12, "pressureSource", "pressure", POROUS_TIME_FLOW_ALL_SOURCES, ValueSource::Element, 0.0};
inline constexpr SourcedValueLayout POROUS_TIME_FLOW_DENSITY_LAYOUT{
    18, 19, "densitySource", "density", POROUS_TIME_FLOW_ALL_SOURCES, ValueSource::Element, 0.0};
inline constexpr SourcedValueLayout POROUS_TIME_FLOW_ENERGY_LAYOUT{
    20, 21, "energySource", "specificEnergy", POROUS_TIME_FLOW_ALL_SOURCES, ValueSource::Element, 0.0};

// One PorousTimeFlowBoundary card (SOL 700): a flow boundary through a porous part of a coupling surface whose
// velocity, pressure, density and energy vary with time. A GasBagLeakage of porosityKind PorousTimeFlowBoundary names
// it; the surface can only be a general coupling surface. A quantity that is not given is that of the Euler element the
// surface cuts.
//
// Record: PorousTimeFlowBoundary;id;flowDirection;velocitySource;velocity;pressureSource;pressure;matId;
//     densitySource;density;energySource;specificEnergy
// flowDirection is the kind of boundary: In (only inflow), Out (only outflow) or Both, Both when blank. velocity is the
// velocity normal to the surface (positive is inflow), pressure the pressure, density and specificEnergy the density
// and specific internal energy of the inflowing material; each is the number or the TableDynamic that its keyword says
// (Element takes no value). matId is the EulerMat of the inflowing material: it is not allowed for flowDirection Out,
// and when it is given the density and the energy of the material must be given too, so the card then reads
// densitySource, energySource and, for a constant, density and specificEnergy as required and writes them out even
// where they equal the default.
struct PorousTimeFlowBoundaryCard
{
    base::EntityId id = 0; // unique among the PorousTimeFlowBoundary cards
    FlowDirection type = FlowDirection::Both;
    SourcedValue velocity{ValueSource::Element, 0.0, 0};
    SourcedValue pressure{ValueSource::Element, 0.0, 0};
    base::EntityId matId = 0; // an EulerMat, 0 when blank
    SourcedValue density{ValueSource::Element, 0.0, 0};
    SourcedValue energy{ValueSource::Element, 0.0, 0};
};

} // namespace oor::model
