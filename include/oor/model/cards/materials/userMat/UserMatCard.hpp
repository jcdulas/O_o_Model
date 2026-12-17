#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <optional>

namespace oor::model
{

// One UserMat card: the generic properties of a user defined material of SOL 400 (hypoelastic or user material model);
// the UserMatService card with the same ID activates the user subroutine.
//
// Record: UserMat;id;userFrameFlag;kinematicQuantities;density;thermalExpansion1;thermalExpansion2;thermalExpansion3;
//     referenceTemperature;structuralDamping;tensionAllowable;compressionAllowable;shearAllowable
// userFrameFlag is 0 (the user stress-strain law is isotropic, the default) or 1 (it is given in a user defined
// coordinate system). kinematicQuantities (0 by default) says which kinematic quantities the subroutine receives
// besides the strains: 0 the incremental strain only, 1, 2 and 3 more quantities of the deformation, 13 and 23 the same
// with the quantities taken at the middle or the end of the increment. density is greater than zero. thermalExpansion1,
// thermalExpansion2 and thermalExpansion3 are the thermal expansion coefficients, absent when blank (when
// thermalExpansion1 is given and the other two are not, the expansion is isotropic). referenceTemperature,
// structuralDamping, tensionAllowable, compressionAllowable and shearAllowable are 0.0 when blank. The material ID is
// in the space every material type shares.
struct UserMatCard
{
    base::EntityId id = 0;
    int userFrameFlag = 0;
    int kinematicQuantities = 0;
    double density = 0.0;
    std::array<std::optional<double>, 3> thermalExpansion{}; // thermalExpansion1, thermalExpansion2, thermalExpansion3
    double referenceTemperature = 0.0;
    double structuralDamping = 0.0;
    double tensionAllowable = 0.0;
    double compressionAllowable = 0.0;
    double shearAllowable = 0.0;
};

} // namespace oor::model
