#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <optional>

namespace oor::model
{

// The kind of nonlinearity of an IsoMatStressDependent.
enum class IsoMatStressDependentType : std::uint8_t
{
    NonlinearElastic, // NonlinearElastic
    Plastic           // Plastic
};

// One IsoMatStressDependent card: the stress dependent properties of an IsoMat (nonlinear elasticity or plasticity).
//
// Record: IsoMatStressDependent;id;tableId;kind;hardeningSlope;yieldFunction;hardeningRule;initialYieldStress;
//     frictionAngle
// tableId is the TableStress (or, for NonlinearElastic, TableStressTemperature) with the stress-strain curve, 0 when
// blank. hardeningSlope is the work hardening slope: it is given or the table is, not both, and a blank hardeningSlope
// is absent. yieldFunction (the yield function: 1 von Mises, 2 Tresca, 3 Mohr-Coulomb, 4 Drucker-Prager) and
// hardeningRule (the hardening rule: 1 isotropic, 2 kinematic, 3 combined) are 1 when blank. initialYieldStress is the
// initial yield point (required for a plastic material) and frictionAngle the internal friction angle in degrees, which
// the Mohr-Coulomb and Drucker-Prager criteria need. A nonlinear elastic material does not use hardeningSlope,
// yieldFunction, hardeningRule, initialYieldStress and frictionAngle; whatever a card gives there is kept as written.
struct IsoMatStressDependentCard
{
    base::EntityId id = 0; // the IsoMat that the card extends
    base::EntityId tableId = 0;
    IsoMatStressDependentType kind = IsoMatStressDependentType::NonlinearElastic;
    std::optional<double> hardeningSlope;
    int yieldFunction = 1;
    int hardeningRule = 1;
    std::optional<double> initialYieldStress;
    std::optional<double> frictionAngle;
};

} // namespace oor::model
