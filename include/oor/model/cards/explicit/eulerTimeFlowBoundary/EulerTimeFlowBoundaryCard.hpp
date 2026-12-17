#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/BoundaryBox.hpp"
#include "oor/model/cards/explicit/EulerFlowBoundaryProperty.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"
#include "oor/model/cards/explicit/ExplicitSupport.hpp"

#include <cstdint>
#include <optional>

namespace oor::model
{

// The four quantities of an EulerTimeFlowBoundary each take a keyword and a value: Element (the value of the Euler
// element next to the boundary, no value), Constant (a number) or Table (a TableDynamic of time). A blank keyword is
// Element. A Constant with no value is zero, which the format does not say; the card needs some number for
// it.
inline constexpr std::uint8_t EULER_TIME_FLOW_ALL_SOURCES = static_cast<std::uint8_t>(
    sourceBit(ValueSource::Element) | sourceBit(ValueSource::Constant) | sourceBit(ValueSource::Table));

// velocitySource and velocity (fields 17 and 18): the velocity normal to the boundary, positive for an inflow.
inline constexpr SourcedValueLayout EULER_TIME_FLOW_VELOCITY_LAYOUT{
    17, 18, "velocitySource", "velocity", EULER_TIME_FLOW_ALL_SOURCES, ValueSource::Element, 0.0};
// pressureSource and pressure (fields 19 and 20).
inline constexpr SourcedValueLayout EULER_TIME_FLOW_PRESSURE_LAYOUT{
    19, 20, "pressureSource", "pressure", EULER_TIME_FLOW_ALL_SOURCES, ValueSource::Element, 0.0};
// densitySource and density (fields 26 and 27). The format names the keyword DESTYP in its description and
// densitySource in its grid.
inline constexpr SourcedValueLayout EULER_TIME_FLOW_DENSITY_LAYOUT{
    26, 27, "densitySource", "density", EULER_TIME_FLOW_ALL_SOURCES, ValueSource::Element, 0.0};
// energySource and specificEnergy (fields 28 and 29): the specific internal energy.
inline constexpr SourcedValueLayout EULER_TIME_FLOW_ENERGY_LAYOUT{
    28, 29, "energySource", "specificEnergy", EULER_TIME_FLOW_ALL_SOURCES, ValueSource::Element, 0.0};

// One EulerTimeFlowBoundary card (SOL 700): a flow boundary of an Euler mesh whose inflow velocity, pressure and
// material properties may depend on time. No other entry of the format has this name.
//
// Record: EulerTimeFlowBoundary;id;contactBodyId;flowType;meshId;meshFace;minX;maxX;minY;maxY;minZ;maxZ;
//     velocitySource;velocity;pressureSource;pressure;matId;densitySource;density;energySource;specificEnergy
// id numbers the card and flowType (In, Out or Both) is required. The faces are chosen as for the other flow cards:
// contactBodyId (a set of ContactSegment cards), else meshFace, else the box. matId is the EulerMat of the material
// that flows in. The format's rules about the fields of the card: matId is not allowed for an Out boundary; a Both
// boundary may define the pressure only (no velocity, no material, no density, no energy); and a material that flows in
// needs its density and energy, which the card reads as densitySource and energySource that are not Element when matId
// is given (the format makes them required in that case). The format ties the card to a TransientTableLoad through a
// loadSetId that this card does not have, so the id is taken as the number a TransientTableLoad excites.
struct EulerTimeFlowBoundaryCard
{
    base::EntityId id = 0;            // unique among the EulerTimeFlowBoundary cards
    base::EntityId contactBodyId = 0; // a set of ContactSegment cards, 0 when blank
    FlowBoundaryType type = FlowBoundaryType::In;
    base::EntityId meshId = 0; // an Euler mesh, 0 when blank
    std::optional<BoundaryFace> meshFace;
    BoundaryBox box;
    SourcedValue velocity{ValueSource::Element, 0.0, 0};
    SourcedValue pressure{ValueSource::Element, 0.0, 0};
    base::EntityId matId = 0; // an EulerMat, 0 when blank
    SourcedValue density{ValueSource::Element, 0.0, 0};
    SourcedValue specificEnergy{ValueSource::Element, 0.0, 0};
};

} // namespace oor::model
