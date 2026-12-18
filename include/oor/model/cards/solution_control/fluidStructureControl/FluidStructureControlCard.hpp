#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace oor::model
{

// The solution strategy of the coupling between the external code and the solver.
enum class FsiCouplingType : std::uint8_t
{
    Explicit, // the default
    Implicit,
};

// The words of couplingKind, in the order of the enumeration.
inline constexpr std::array<std::string_view, 2> FLUID_STRUCTURE_COUPLING_WORDS{"ExplicitSolver", "ImplicitSolver"};

// The interface that the service implements: DesignVariables is the basic interface, Displacement the extended one.
enum class FsiServiceInterface : std::uint8_t
{
    Dv, // the default
    U,
};

// The words of interfaceKind, in the order of the enumeration.
inline constexpr std::array<std::string_view, 2> FLUID_STRUCTURE_INTERFACE_WORDS{"DesignVariables", "Displacement"};

// One FluidStructureControl card (SOL 400): the analysis type of an external fluid-structure simulation, for the
// service serviceName that the file management statement ServiceConnection defines. No other entry of the format has
// this name.
//
// Record: FluidStructureControl;serviceName;couplingKind;frequency;interfaceKind
// serviceName is required, at most eight characters, and is kept as the deck wrote it; the WettedSurfaceLoad cards of
// the service carry the same name. couplingKind is ExplicitSolver when blank, frequency (a positive integer, the update
// frequency per time step, which the format ties to the ImplicitSolver strategy) is 1 and interfaceKind is
// DesignVariables; all three defaults are static, so a card leaves the field blank when it holds the default.
//
// The card has no ID (IdSpace::None, category Other): the service name identifies it,
// `model.fluidStructureControl["fsisrv"]` finds it without regard to the case. The format does not say how many
// FluidStructureControl cards a service may have; the library does not limit them.
struct FluidStructureControlCard
{
    static constexpr FsiCouplingType DEFAULT_TYPE = FsiCouplingType::Explicit;
    static constexpr std::int32_t DEFAULT_FREQUENCY = 1;
    static constexpr FsiServiceInterface DEFAULT_ANALYSIS = FsiServiceInterface::Dv;

    std::string serviceName;
    FsiCouplingType type = DEFAULT_TYPE;
    std::int32_t frequency = DEFAULT_FREQUENCY;
    FsiServiceInterface analysis = DEFAULT_ANALYSIS;
};

} // namespace oor::model
