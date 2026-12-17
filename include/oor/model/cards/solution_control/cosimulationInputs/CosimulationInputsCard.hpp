#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

namespace oor::model
{

// A physical quantity that the co-simulation partner gives the solver: forces, or temperatures as a temperature load.
enum class CosimulationInputQuantity : std::uint8_t
{
    Force,
    Temp,
};

// The words of quantity<i>, in the order of the enumeration.
inline constexpr std::array<std::string_view, 2> COSIMULATION_INPUT_WORDS{"Force", "Temperature"};

// One CosimulationInputs card (SOL 400): the physical quantities of input that the solver receives from the
// co-simulation partner. A CosimulationService names it in its inputId.
//
// Record: CosimulationInputs;id;quantity1;quantity2
// quantity1 is PointForceLoad when blank (the format's default for a quantity); quantity2 is blank when there is no
// second quantity. The format names the force and the temperature only; a quantity given twice has no meaning and is
// refused (the format does not say so: it lists the quantities as a set). The id is unique among the CosimulationInputs
// cards (IdSpace::PerCardType, category CosimulationInput).
struct CosimulationInputsCard
{
    base::EntityId id = 0;
    std::vector<CosimulationInputQuantity> quantities{CosimulationInputQuantity::Force}; // one or two, distinct
};

} // namespace oor::model
