#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <limits>

namespace oor::model
{

// How a CreepMat card gives the creep characteristics.
enum class CreepMatForm : std::uint8_t
{
    Blank, // form left blank: the creep law of kind and the coefficients a to g (the format names no
           // default)
    CrLaw, // CreepLaw: an empirical creep law
    Table  // Table: the creep model parameters Kp, Cp and Cs as TableStress tables
};

// One CreepMat card: the creep characteristics of an IsoMat, AnisoMat2D or AnisoMat3D, from an empirical creep law or
// from tables.
//
// Record: CreepMat;id;referenceTemperature;exponent;form;primaryStiffnessTableId;primaryDampingTableId;
//     secondaryDampingTableId;threshold;kind;coefficientA;coefficientB;coefficientC;coefficientD;coefficientE;
//     coefficientF;coefficientG
// referenceTemperature is the temperature at which the characteristics are defined (0.0 when blank), exponent the
// temperature dependent term of the creep rate (0 < exponent < 1, 1.0E-9 when blank) and threshold the threshold of the
// creep process, a fraction of Young's modulus (0 < threshold < 1.0E-3, 1.0E-5 when blank). With form = Table the three
// tables primaryStiffnessTableId, primaryDampingTableId and secondaryDampingTableId of the parameters are TableStress
// cards and the second line must be blank; otherwise kind is one of 111, 112, 121, 122, 211, 212, 221, 222 and 300, the
// coefficients that the law does not use are blank (g for the types ending in 2; c, e, f and g for 300) and no table is
// given. The coefficients are kept in `coefficients` in the order a to g, NaN where blank.
struct CreepMatCard
{
    static constexpr double DEFAULT_EXPONENT = 1.0e-9;
    static constexpr double DEFAULT_THRESHOLD = 1.0e-5;
    static constexpr double BLANK = std::numeric_limits<double>::quiet_NaN(); // a coefficient left blank

    base::EntityId id = 0; // the IsoMat, AnisoMat2D or AnisoMat3D that the card extends
    double referenceTemperature = 0.0;
    double exponent = DEFAULT_EXPONENT;
    CreepMatForm form = CreepMatForm::Blank;
    base::EntityId primaryStiffnessTableId = 0;
    base::EntityId primaryDampingTableId = 0;
    base::EntityId secondaryDampingTableId = 0;
    double threshold = DEFAULT_THRESHOLD;
    int kind = 0;                                                                           // 0 where blank
    std::array<double, 7> coefficients = {BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK}; // a b c d e f g
};

} // namespace oor::model
