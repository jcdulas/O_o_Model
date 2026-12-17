#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace oor::model
{

// How the forces received from the co-simulation partner are applied.
enum class CosimulationForceMode : std::uint8_t
{
    NoFollow, // as received, over the whole increment (the default)
    Follow,   // as follower forces
};

// The words of followerForces, in the order of the enumeration.
inline constexpr std::array<std::string_view, 2> COSIMULATION_FORCE_WORDS{"NoFollower", "Follower"};

// One CosimulationService card (SOL 400): a co-simulation service, with the coupled areas and the physical quantities
// it exchanges. A CosimulationSelection names it by its id.
//
// Record: CosimulationService;id;serviceName;followerForces;inputAreaId;inputId;outputAreaId;outputId
// serviceName is required and is kept as the deck wrote it (any characters are acceptable, upper or lower case or
// mixed). followerForces is NoFollower when blank. The four IDs are positive integers: inputAreaId is the
// CosimulationArea that receives the partner's input, inputId the CosimulationInputs that says what it receives,
// outputAreaId the CosimulationArea that gives the output and outputId the CosimulationOutputs that says what it gives.
// The format asks for inputAreaId equal to outputAreaId today: a rule between fields that the check of the model
// reports (a card with two different areas is still read). The id is unique among the CosimulationService cards
// (IdSpace::PerCardType, category CosimulationService).
struct CosimulationServiceCard
{
    static constexpr CosimulationForceMode DEFAULT_FORCE_MODE = CosimulationForceMode::NoFollow;

    base::EntityId id = 0;
    std::string serviceName;
    CosimulationForceMode followerForces = DEFAULT_FORCE_MODE;
    base::EntityId inputAreaId = 0;
    base::EntityId inputId = 0;
    base::EntityId outputAreaId = 0;
    base::EntityId outputId = 0;
};

} // namespace oor::model
