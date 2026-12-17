#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// One FluidMat card: the material of a fluid element in a coupled fluid-structure analysis.
//
// Record: FluidMat;id;bulkModulus;density;soundSpeed;structuralDamping;normalizedAdmittance
//
// bulkModulus, density and soundSpeed are related by soundSpeed^2 = bulkModulus / density and two of them are enough:
// the card is stored with the three, the one a blank card leaves out computed from the two it gives (resolved, and
// always written). When a card gives all three and they disagree, the program uses bulkModulus and density: the card
// keeps soundSpeed as it was given. structuralDamping is 0.0 when blank, normalizedAdmittance (the normalised
// admittance of a porous material) is absent when blank. With a normalizedAdmittance, bulkModulus and density may be
// negative.
struct FluidMatCard
{
    base::EntityId id = 0;
    double bulkModulus = 0.0;       // bulk modulus
    double density = 0.0;           // mass density
    double soundSpeed = 0.0;        // speed of sound
    double structuralDamping = 0.0; // fluid element damping coefficient
    std::optional<double> normalizedAdmittance;
};

} // namespace oor::model
