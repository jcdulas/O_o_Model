#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"
#include "oor/model/cards/explicit/ExplicitSupport.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// trigger (field 3): the offset of the time dependent parameters is a time, and Time is the only word. A blank trigger
// is Time.
enum class GasBagTrigger : std::uint8_t
{
    Time
};
inline constexpr std::array<std::string_view, 1> GAS_BAG_TRIGGER_WORDS{"Time"};

// specificHeatSource and specificHeatPressure (fields 25 and 26): the specific heat at constant pressure of the gas is
// a constant, the only variation the format lists. A blank specificHeatSource is Constant; specificHeatPressure has no
// default (the layout's 0.0 is a value the card refuses, so a blank specificHeatPressure is reported by the card).
inline constexpr SourcedValueLayout GAS_BAG_SPECIFIC_HEAT_LAYOUT{
    25, 26, "specificHeatSource", "specificHeatPressure", sourceBit(ValueSource::Constant), ValueSource::Constant, 0.0};

// One GasBag card (SOL 700): a gas bag, the uniform pressure within a closed volume that the surface surfaceId
// encloses. The pressure follows from the gas inside (its initial state, the inflators that fill it and the holes and
// porous parts that let it out) and from the environment around the bag. EulerLagrangeCoupling has the same fields for
// a bag that is meshed with Euler elements.
//
// Record: GasBag;id;surfaceId;trigger;triggerOffset;porosityId;inflatorId;heatTransferId;initialGasId;
//     specificHeatSource;specificHeatPressure;gasConstant;environmentPressure;reverseNormals;checkNormals;
//     initialPressure;initialTemperature;environmentTemperature
// (the layout also spells specificHeatPressure as GPGASV, a misprint; the card reads specificHeatPressure).
// triggerOffset is marked required, but a gas bag with no trigger has no use for it: a blank triggerOffset is no
// offset. initialPressure defaults to environmentPressure and environmentTemperature to initialTemperature, so the card
// keeps both resolved and always writes them. The format says that reverseNormals = On switches checkNormals on
// whatever its value; the card keeps the checkNormals it is given.
//
// The IDs: id numbers the bag (unique among the GasBag cards). surfaceId names the ContactElemSurface,
// ContactBoxRegion, ContactPropertyRegion, ContactMaterialRegion or ContactSegment of the surface. porosityId is the
// number of a set of GasBagLeakage cards (a set ID), inflatorId the number of a set of InflatorInlet cards (a set ID)
// and initialGasId the number of an InitialGasComposition. heatTransferId is the number of a set of GasBagHeatTransfer
// cards (a set ID too: the target is ReferenceTarget::HeatLossSet). A blank ID (0) is a bag without that part.
struct GasBagCard
{
    base::EntityId id = 0;
    base::EntityId surfaceId = 0;
    GasBagTrigger trigger = GasBagTrigger::Time;
    double triggerOffset = 0.0;        // the offset in time, 0.0 for none
    base::EntityId porosityId = 0;     // a set of GasBagLeakage cards, 0 for no porosity
    base::EntityId inflatorId = 0;     // a set of InflatorInlet cards, 0 for no inflator
    base::EntityId heatTransferId = 0; // a set of GasBagHeatTransfer cards, 0 for no heat transfer
    base::EntityId initialGasId = 0;   // an InitialGasComposition, 0 for no initial gas composition
    SourcedValue specificHeat{ValueSource::Constant, 0.0, 0};
    double gasConstant = 0.0;         // the gas constant, greater than zero
    double environmentPressure = 0.0; // the pressure of the environment
    Switch reverse = Switch::On;
    Switch check = Switch::On;
    double initialPressure = 0.0;        // the initial pressure, environmentPressure when the field is blank
    double initialTemperature = 0.0;     // the initial temperature, greater than zero
    double environmentTemperature =
        0.0; // the temperature of the environment, initialTemperature when the field is blank
};

} // namespace oor::model
