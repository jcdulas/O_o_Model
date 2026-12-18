#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// synchronous of a rotordynamic analysis: the rotors turn with the reference rotor (SynchronousWhirl) or at speeds of
// their own (AsynchronousWhirl). A blank is allowed for a static analysis.
enum class RotorSynchronisation : std::uint8_t
{
    NotGiven, // blank
    Sync,     // SynchronousWhirl
    Async     // AsynchronousWhirl
};

// The unit of the speeds of a RotordynamicParams card.
enum class RotorSpeedUnit : std::uint8_t
{
    Rpm, // RevolutionsPerMinute: revolutions per minute
    Freq // Frequency: revolutions (cycles) per unit time
};

// One RotordynamicParams card: the parameters of a rotordynamic analysis (selected by RotordynamicParams in Case
// Control; several cards may share an id).
//
// Record: RotordynamicParams;id;synchronous;referenceRotorId;speedUnit;speedLow;speedHigh;speed;rotorSuperelementId;
//     viscousDampingFrequency;structuralDampingFrequency;hybridDampingFrequency
// The reference rotor is referenceRotorId (defined in superelement rotorSuperelementId, 0 for the residual structure:
// only then is it a rotor of the model, a Rotor reference; a rotor of a superelement is a card of that part). speedLow
// and speedHigh are the speed range of a synchronous analysis, speed the speed of an asynchronous or static one;
// viscousDampingFrequency, structuralDampingFrequency and hybridDampingFrequency are the whirl frequencies of the rotor
// damping terms, in radians per unit time.
struct RotordynamicParamsCard
{
    base::EntityId id = 0;
    RotorSynchronisation synchronous = RotorSynchronisation::NotGiven;
    base::EntityId referenceRotorId = 0;
    RotorSpeedUnit speedUnit = RotorSpeedUnit::Rpm;
    double speedLow = 0.0;
    double speedHigh = 99999.0;
    double speed = 0.0;
    std::int32_t rotorSuperelementId = 0;
    double viscousDampingFrequency = 0.0;
    double structuralDampingFrequency = 0.0;
    double hybridDampingFrequency = 0.0;
};

} // namespace oor::model
