#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The analysis a ShellAxisymProp is for (the analysisType field): structural, heat transfer or both. The enumerators
// are numbered in the order of SHELL_AXISYM_PROP_ANALYSIS_WORDS.
enum class ShellAxisymPropAnalysis : std::uint8_t
{
    Structural,    // Structural
    Heat,          // Heat
    StructuralHeat // StructuralAndHeat (the default)
};

inline constexpr std::array<std::string_view, 3> SHELL_AXISYM_PROP_ANALYSIS_WORDS{"Structural", "Heat",
                                                                                  "StructuralAndHeat"};

// One ShellAxisymProp card (SOL 400): the property of the axisymmetric line element ShellAxisym.
//
// Record: ShellAxisymProp;id;matId;thickness1;thickness2;analysisType
// Field 3 is a blank cell of the layout, and thickness1 is field 4. id is a property ID, which must be unique among all
// the properties: the card is a primary property. matId is a structural material (IsoMat, AnisoMat2D, AxisymOrthoMat,
// OrthoMat2D, OrthoMat3DNonlinear or HyperelasticMat) or, for heat transfer, a HeatIsoMat or a HeatAnisoMat: the
// reference is to the material space, which falls back to the thermal materials when no structural one has the ID.
// thickness1 is the thickness at shearModulus1 (greater than 0.0) and has no default, so it is required. thickness2 is
// the thickness at shearModulus2 (the format says 0.0 or more): for an element with two grid points only thickness1
// counts, and for a three-point element a thickness2 that is blank or 0.0 means a constant thickness, so a blank
// thickness2 is stored as 0.0 and written as a blank. analysisType is Structural, Heat or StructuralAndHeat and is
// StructuralAndHeat when blank. That ShellAxisymProp is not supported in the NLPERF SOL 400 and the absence of
// composite materials are rules of the solution that the card does not look at.
struct ShellAxisymPropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    double thickness1 = 0.0;
    double thickness2 = 0.0; // 0.0 when blank: a constant thickness
    ShellAxisymPropAnalysis analysisType = ShellAxisymPropAnalysis::StructuralHeat;
};

} // namespace oor::model
