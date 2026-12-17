#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

namespace oor::model
{

// A physical quantity that the solver gives the co-simulation partner: the displacement, velocity or acceleration of
// the coupled area, always in the basic coordinate system.
enum class CosimulationOutputQuantity : std::uint8_t
{
    Disp,
    Velo,
    Acce,
};

// The words of quantity<i>, in the order of the enumeration.
inline constexpr std::array<std::string_view, 3> COSIMULATION_OUTPUT_WORDS{"Displacement", "Velocity", "Acceleration"};

// One CosimulationOutputs card (SOL 400): the physical quantities of output that the solver provides to the
// co-simulation partner. A CosimulationService names it in its id.
//
// Record: CosimulationOutputs;id;quantity1;quantity2;quantity3
// One or any combination of Displacement, Velocity and Acceleration, in the order the deck gives them. The format gives
// no default, so at least one is required; a quantity given twice is not a combination and is refused (the format lists
// the three as a set). A blank field between two quantities is skipped. The id is unique among the CosimulationOutputs
// cards (IdSpace::PerCardType, category CosimulationOutput).
struct CosimulationOutputsCard
{
    base::EntityId id = 0;
    std::vector<CosimulationOutputQuantity> quantities; // one to three, distinct
};

} // namespace oor::model
