#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// Where the stress and strain of a cohesive element are given (the output field of a CohesiveProp). The enumerators are
// numbered in the order of COHESIVE_PROP_OUTPUT_WORDS.
enum class CohesivePropOutput : std::uint8_t
{
    Grid, // Nodes (the default): at the corner grid points
    Gauss // GaussPoints: at the Gauss points
};

inline constexpr std::array<std::string_view, 2> COHESIVE_PROP_OUTPUT_WORDS{"Nodes", "GaussPoints"};

// The values of the integration field: the integration scheme of the element.
inline constexpr std::int32_t COHESIVE_PROP_INTEGRATION_GAUSS = 0;
// Newton-Cotes / Lobatto, for very stiff interfaces.
inline constexpr std::int32_t COHESIVE_PROP_INTEGRATION_LOBATTO = 1;

// One CohesiveProp card (SOL 400): the property of the interface cohesive zone elements (CohesiveQuad, CohesiveHexa,
// CohesivePenta and CohesiveAxisymQuad), which simulate the onset and growth of a delamination.
//
// Record: CohesiveProp;id;matId;integration;thickness;output;tangentStiffness
// id is a property ID, in the space of all the properties (the format asks for an ID that no other property has, and
// one CohesiveProp per ID). matId names a CohesiveMat, the cohesive law, which is a material. integration is 0 (Gauss
// integration, when blank) or 1 (Newton-Cotes / Lobatto). thickness is the thickness, greater than zero and 1.0 when
// blank; it applies to the CohesiveQuad only. output is Nodes (when blank) or GaussPoints; the format says that
// integration = 1 sets output to Nodes, which the solver does: the card keeps the word it was given, as the other cards
// keep a value the solver overrides. tangentStiffness is 0 (a secant stiffness matrix, when blank) or 1 (a tangent
// one).
struct CohesivePropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;                                   // a CohesiveMat
    std::int32_t integration = COHESIVE_PROP_INTEGRATION_GAUSS; // integration: 0 or 1
    double thickness = 1.0;                                     // thickness, greater than zero
    CohesivePropOutput output = CohesivePropOutput::Grid;       // output
    std::int32_t tangentStiffness = 0;                          // tangentStiffness: 0 secant matrix, 1 tangent matrix
};

} // namespace oor::model
