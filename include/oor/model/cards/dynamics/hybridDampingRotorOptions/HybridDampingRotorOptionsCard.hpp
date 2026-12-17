#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The rotorSeparation field of a HybridDampingRotorOptions: whether the rotor stiffness, mass and structural damping
// are taken out of the hybrid damping calculation. The enumerators are numbered in the order of ROTOR_SEPARATION_WORDS.
enum class RotorSeparation : std::uint8_t
{
    No,
    Yes // the default
};

inline constexpr std::array<std::string_view, 2> ROTOR_SEPARATION_WORDS{"No", "Yes"};

// One HybridDampingRotorOptions card: the parameter damping (structural, material and Rayleigh) of a Case Control
// RotorDampingSelection or SuperelementDampingSelection, and the HybridDamping entry of the hybrid modal damping.
//
// Record: HybridDampingRotorOptions;id;structuralDamping;alphaCoefficient1;alphaCoefficient2;hybridDampingId;
//     structuralDampingFactor;rotorSeparation;structuralDampingFrequency;materialDampingFrequency;
//     hybridDampingFrequency
// The Case Control RotorDampingSelection (residual structure) and SuperelementDampingSelection (a superelement) name
// the card by its ID; once selected, its values, defaults included, replace the damping the Parameter entries give. A
// blank real is the format
//  default: structuralDamping, alphaCoefficient1, alphaCoefficient2, structuralDampingFrequency,
//    materialDampingFrequency and hybridDampingFrequency are 0.0 and structuralDampingFactor is 1.0. hybridDampingId is
//    the number of a
// HybridDamping (0 when blank: no hybrid damping). structuralDampingFrequency, materialDampingFrequency and
// hybridDampingFrequency are the average frequencies, in radians per unit time, with which the structural, material and
// hybrid damping of a transient response are turned into equivalent viscous damping: 0.0 means no such damping, and
// they must not be negative.
struct HybridDampingRotorOptionsCard
{
    base::EntityId id = 0;                // unique among the HybridDampingRotorOptions cards
    double structuralDamping = 0.0;       // structural damping coefficient
    double alphaCoefficient1 = 0.0;       // mass part of the Rayleigh damping
    double alphaCoefficient2 = 0.0;       // stiffness part of the Rayleigh damping
    base::EntityId hybridDampingId = 0;   // a HybridDamping, 0 for none
    double structuralDampingFactor = 1.0; // scale factor of the material damping
    RotorSeparation rotorSeparation = RotorSeparation::Yes;
    double structuralDampingFrequency = 0.0; // transient frequency of the structural damping
    double materialDampingFrequency = 0.0;   // transient frequency of the material damping
    double hybridDampingFrequency = 0.0;     // transient frequency of the hybrid damping
};

} // namespace oor::model
