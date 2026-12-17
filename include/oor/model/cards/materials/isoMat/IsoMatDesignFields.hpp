#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of an IsoMat that a DesignMatRelationLinear or DesignMatRelationEquation drives, by the name the format
//  gives them (a DesignMatRelationLinear or DesignMatRelationEquation names a field by fieldName and never by
//  position): youngsModulus, shearModulus, poissonRatio, density, thermalExpansion, referenceTemperature,
//  structuralDamping, tensionAllowable, compressionAllowable and shearAllowable. A DesignFieldConstants entry reads
//  them by the same names.
[[nodiscard]] const DesignableCard& isoMatDesignFields();

} // namespace oor::model
