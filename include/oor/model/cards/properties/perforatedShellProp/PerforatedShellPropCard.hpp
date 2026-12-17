#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The pattern of the holes of a perforated shell (the topology field): on a square grid, a triangular grid or a
// hexagonal one. The enumerators are numbered in the order of PERFORATED_SHELL_PROP_TOPOLOGY_WORDS.
enum class PerforatedShellPropTopology : std::uint8_t
{
    Square, // Square
    Tria,   // Triangular
    Hexa    // Hexagonal
};

inline constexpr std::array<std::string_view, 3> PERFORATED_SHELL_PROP_TOPOLOGY_WORDS{"Square", "Triangular",
                                                                                      "Hexagonal"};

// One PerforatedShellProp card: the property of a perforated shell of a trim component (TrimComponent) made of a porous
// elastic material. The shell elements of the trim component name it by id. The card is for the Bulk Data of a trim
// component (`[model;TrimComponent]=trmid`) only; the library does not look at where it stands.
//
// Record: PerforatedShellProp;id;matId;thickness;holeSpacing;holeRadius;topology;fluidDensity;fluidViscosity;
//     homogenization
// The format spells the pattern TOPOLGY in the layout and topology in the description of the fields; the card calls it
// topology. matId is an IsoMat. thickness (the thickness), holeSpacing (the distance between the holes), holeRadius
// (the radius of a hole), fluidDensity (the density of the fluid) and fluidViscosity (its viscosity) are real numbers
// greater than zero. The format gives none of these fields nor topology a default, so all of them are required.
// homogenization is the homogenisation flag, 0 or 1; it is 1 when blank, and then the stiffness and the density vary
// with the porosity, while 0 uses the stiffness as it is given.
struct PerforatedShellPropCard
{
    base::EntityId id = 0; // unique among the properties
    base::EntityId matId = 0;
    double thickness = 0.0;
    double holeSpacing = 0.0;
    double holeRadius = 0.0;
    PerforatedShellPropTopology topology = PerforatedShellPropTopology::Square;
    double fluidDensity = 0.0;
    double fluidViscosity = 0.0;
    std::int32_t homogenization = 1;

    [[nodiscard]] bool operator==(const PerforatedShellPropCard&) const noexcept = default;
};

} // namespace oor::model
