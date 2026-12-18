#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/aero/AeroSupport.hpp"

#include <optional>
#include <string>

namespace oor::model
{

// One AeroDownwash card: the normal wash (downwash) loading that goes with one control vector of the aerodynamic
// configuration. The downwash is a matrix given by name, and the program turns it into forces on the aerodynamic grid
// for the nonlinear static aeroelastic trim. Which AeroConfigurationName the card belongs to is decided by the Case
// Control, or by the BEGIN AeroConfigurationName partition of the Bulk Data; neither is part of the card.
//
// Record: AeroDownwash;machNumber;symmetricXz;symmetricXy;controlVectorId;matrixName;interpolationMatrixName
// machNumber is zero or more and not 1.0 (`checkForceMach`). symmetricXz and symmetricXy are one of Symmetric,
// Asymmetric and Antisymmetric, the symmetry of the force vector about the xz and the xy planes
// (`FORCE_SYMMETRY_WORDS`). The format gives neither a default nor a blank for them, so both are required, like
// controlVectorId, the number of the AeroControlVector that holds the control parameters of the vector, and matrixName,
// the name of the DirectMatrix or DirectMatrixAeroJ matrix that gives the downwash. interpolationMatrixName is the name
// of a DirectMatrixAeroJInterference matrix with the downwash of the interference elements of an AeroBody body: it is
// needed only when those elements have a downwash, so it may be blank. The program expects an AeroDownwash for each
// Mach number and symmetry the analysis uses.
//
// The two matrix names are names, not references: the library does not follow them (a check of the model matches
// matrixName with the name of a DirectMatrix or DirectMatrixAeroJ card and interpolationMatrixName with the name
// of a DirectMatrixAeroJInterference card, without regard to the case). They are kept as written.
struct AeroDownwashCard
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
