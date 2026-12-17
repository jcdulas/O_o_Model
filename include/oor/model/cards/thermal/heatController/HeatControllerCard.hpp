#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The sensorForm field of a HeatController: what the sensor measures. The format allows the temperature only,
// Temperature (the default).
enum class SensorForm : std::uint8_t
{
    Temperature
};

inline constexpr std::array<std::string_view, 1> HEAT_CONTROLLER_SENSOR_FORM_WORDS{"Temperature"};

// The controllerKind field of a HeatController: the kind of controller. The format allows the thermostat only,
// Thermostat (the default).
enum class ControlType : std::uint8_t
{
    Thermostat
};

inline constexpr std::array<std::string_view, 1> HEAT_CONTROLLER_TYPE_WORDS{"Thermostat"};

// The controlLaw numbers of a HeatController, 1 to 11: 1 to 6 are the thermostat curves (heating, cooling and the other
// on/off patterns of the dead band between lowerLimit and upperLimit), 7 is bang-bang, 8 proportional, 9 steady state,
// 10 and 11 the two forms of a PID controller.
inline constexpr std::int32_t HEAT_CONTROLLER_MIN_CONTROL_LAW = 1;
inline constexpr std::int32_t HEAT_CONTROLLER_MAX_CONTROL_LAW = 11;

// One HeatController card: the controller that the controlNode field of a HeatFluxVectorLoad, HeatVolumeSourceLoad,
// HeatFluxControlledLoad, RadiationToSpace, FreeConvection or ForcedConvection names in a heat transfer analysis.
//
// Record: HeatController;id;sensorNode;sensorForm;controllerKind;lowerLimit;upperLimit;controlLaw;initialState;
//     timeStep;delayTime;timeConstant
// The ID is the controller node: a heat card names it with controlNode, which is a plain number there (a grid or scalar
// point of the same number combines its logic with the controller, so the number is not an ID the model can look up).
// sensorNode is the grid point or scalar point that measures the temperature. lowerLimit and upperLimit are required:
// the limits of the dead band of a thermostat (for controlLaw 9 to 11 lowerLimit is the set temperature and upperLimit
// is not used, but the format still marks both as required). controlLaw is required and has no default. initialState,
// the initial value of the controller, is 0.0 or 1.0: the controller starts either off or on, and no value between the
// two has a meaning. timeStep, delayTime and timeConstant are times that default to 0.0 although they are meant to be
// positive, so the card accepts zero and refuses a negative time.
struct HeatControllerCard
{
    base::EntityId id = 0;         // unique among the HeatController cards
    base::EntityId sensorNode = 0; // a grid point or a scalar point
    SensorForm sensorForm = SensorForm::Temperature;
    ControlType controllerKind = ControlType::Thermostat;
    double lowerLimit = 0.0;
    double upperLimit = 0.0;
    std::int32_t controlLaw = 0;
    double initialState = 0.0;
    double timeStep = 0.0;
    double delayTime = 0.0;
    double timeConstant = 0.0;
};

} // namespace oor::model
