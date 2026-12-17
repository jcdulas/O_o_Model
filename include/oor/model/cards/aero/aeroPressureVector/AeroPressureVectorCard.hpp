#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/aero/AeroSupport.hpp"

#include <optional>
#include <string>

namespace oor::model
{

// One AeroPressureVector card: a vector of pressure per unit dynamic pressure that goes with one control vector of the
// aerodynamic configuration. The pressure is a matrix given by name, and the program turns it into forces on the
// aerodynamic grid for the nonlinear static aeroelastic trim. The AeroConfigurationName the card belongs to is chosen
// by the Case Control, which is not part of the card.
//
// Record: AeroPressureVector;machNumber;symmetricXz;symmetricXy;controlVectorId;matrixName;interpolationMatrixName
// pressure per unit dynamic pressure and not the downwash): machNumber is zero or more and not 1.0 (`checkForceMach`);
// symmetricXz and symmetricXy are one of Symmetric, Asymmetric and Antisymmetric (`FORCE_SYMMETRY_WORDS`) and, with no
// default or blank in the format , both are required, as are controlVectorId (the AeroControlVector of the control
// parameters) and DirectMatrixAeroJ (the name of a DirectMatrix or DirectMatrixAeroJ matrix). interferenceMatrixName,
// the name of the DirectMatrixAeroJInterference matrix of the AeroBody interference elements, is needed only when those
// elements have a nonzero downwash and may be blank.
//
// The matrix names are names, not references: they are kept as written, and a check of the model matches them with the
// names of the matrix cards without regard to the case.
struct AeroPressureVectorCard
{
    double machNumber = 0.0;
    ForceSymmetry symmetricXz = ForceSymmetry::Symmetric;
    ForceSymmetry symmetricXy = ForceSymmetry::Symmetric;
    base::EntityId controlVectorId = 0;                 // an AeroControlVector
    std::string matrixName;                             // the name of a DirectMatrix or DirectMatrixAeroJ matrix
    std::optional<std::string>
        interpolationMatrixName; // the name of a DirectMatrixAeroJInterference matrix, none when blank
};

} // namespace oor::model
