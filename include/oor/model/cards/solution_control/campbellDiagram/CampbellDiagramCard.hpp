#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/solution_control/rotordynamicParams/RotordynamicParamsCard.hpp"

#include <cstdint>
#include <optional>
#include <string>

namespace oor::model
{

// One CampbellDiagram card: the parameters of the generation of a Campbell diagram and of the tracking of the modes
// along it.
//
// Record: CampbellDiagram;id;varyingParameter;discreteValuesId;speedUnit;modeTrackingMethod;correlationThreshold;
//     trackingSwitch;trackedModeCount;printCorrelation
// varyingParameter is the parameter that varies and Speed is the only one the format allows (the speed of the reference
// rotor), speedUnit the unit of the speeds (RevolutionsPerMinute or Frequency, the unit RotordynamicParams already has)
// that the DesignDiscreteValues gives; the format gives neither a default, so a blank is kept blank (`std::string`
// empty and `std::nullopt`) and written as a blank, and the checks of the solution judge it. discreteValuesId is the
// DesignDiscreteValues that lists the values of the varying parameter. modeTrackingMethod chooses the mode tracking: 0
// numerical (the default), 1 both the numerical and the eigenvector based, 2 eigenvector based only.
// correlationThreshold, the threshold of the mode correlation, is 0.7 when blank, trackingSwitch is 0 (use the modes of
// the last rotor speed whose tracking succeeded) or 1 (use the modes of the speed whose tracking failed),
// trackedModeCount the number of modes to track, which the format gives no default (the solver takes the first modes
// with a positive imaginary part), and printCorrelation 1 prints the correlation matrix at each rotor speed (0 by
// default). The defaults of modeTrackingMethod, correlationThreshold, trackingSwitch and printCorrelation do not depend
// on another field, so they are stored as they are and written as blanks. The id has its own space
// (IdSpace::PerCardType).
struct CampbellDiagramCard
{
    static constexpr std::int32_t DEFAULT_MODE_TRACKING_METHOD = 0;
    static constexpr double DEFAULT_CORRELATION_THRESHOLD = 0.7;
    static constexpr std::int32_t DEFAULT_TRACKING_SWITCH = 0;
    static constexpr std::int32_t DEFAULT_PRINT_CORRELATION = 0;

    base::EntityId id = 0;
    std::string varyingParameter; // "Speed" or empty when blank
    base::EntityId discreteValuesId = 0;
    std::optional<RotorSpeedUnit> type;
    std::int32_t modeTrackingMethod = DEFAULT_MODE_TRACKING_METHOD;
    double correlationThreshold = DEFAULT_CORRELATION_THRESHOLD;
    std::int32_t trackingSwitch = DEFAULT_TRACKING_SWITCH;
    std::optional<std::int32_t> trackedModeCount;
    std::int32_t printCorrelation = DEFAULT_PRINT_CORRELATION;

    [[nodiscard]] bool operator==(const CampbellDiagramCard&) const noexcept = default;
};

} // namespace oor::model
