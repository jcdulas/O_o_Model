#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of an OrthoMat2D that a DesignMatRelationLinear or DesignMatRelationEquation drives, by the name the
// format gives them: youngsModulus1, youngsModulus2, poissonRatio12, shearModulus12, shearModulus1Z, shearModulus2Z,
// density, thermalExpansion1, thermalExpansion2, referenceTemperature, tensionStrength1, compressionStrength1,
// tensionStrength2, compressionStrength2, shearStrength, structuralDamping, interactionTerm12 and strainAllowables.
// compressionStrength1 and compressionStrength2 blank are tensionStrength1 and tensionStrength2; the card stores them
// resolved and a design of tensionStrength1 does not move them.
[[nodiscard]] const DesignableCard& orthoMat2DDesignFields();

} // namespace oor::model
