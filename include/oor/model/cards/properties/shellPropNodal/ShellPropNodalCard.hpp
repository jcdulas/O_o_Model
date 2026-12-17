#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// The enumerators of this file are numbered in the order of the array of words that follows each, so the position of a
// word is the value of its enumerator (`keywordText` and `parseKeyword` of explicit/ExplicitSupport.hpp).

// The formulation of the shell (formulation).
enum class ShellPropNodalForm : std::uint8_t
{
    Hughes,   // HughesLiu: Hughes-Liu
    Blt,      // BelytschkoLinTsay: Belytschko-Lin-Tsay
    Keyhoff,  // KeyHoff: Key-Hoff
    C0Tria,   // C0Triangle: the C0 triangle
    Membrane, // Membrane: a membrane, with no bending
    Dummy     // Dummy: a dummy element, for fluid-structure coupling only
};

inline constexpr std::array<std::string_view, 6> SHELL_PROP_NODAL_FORM_WORDS{
    "HughesLiu", "BelytschkoLinTsay", "KeyHoff", "C0Triangle", "Membrane", "Dummy"};

// The quadrature through the thickness (quadrature).
enum class ShellPropNodalQuadrature : std::uint8_t
{
    Gauss,  // Gauss (the default)
    Lobatto // LobattoPoints
};

inline constexpr std::array<std::string_view, 2> SHELL_PROP_NODAL_QUADRATURE_WORDS{"Gauss", "LobattoPoints"};

// The reference surface of the shell (referenceSurface).
enum class ShellPropNodalReference : std::uint8_t
{
    Top,    // Top
    Middle, // matId (the default)
    Bottom  // Bottom
};

inline constexpr std::array<std::string_view, 3> SHELL_PROP_NODAL_REFERENCE_WORDS{"Top", "MidSurface", "Bottom"};

// Whether the spin correction is applied (spinCorrection).
enum class ShellPropNodalSpinCorrection : std::uint8_t
{
    No, // No (the default)
    Yes // Yes
};

inline constexpr std::array<std::string_view, 2> SHELL_PROP_NODAL_SPIN_CORRECTION_WORDS{"No", "Yes"};

// The method of the transverse shear (transverseShear).
enum class ShellPropNodalTransverseShear : std::uint8_t
{
    Linear,     // Linear
    Constant,   // Constant
    Approximate // ConstantApproximation: approximated constant shear
};

inline constexpr std::array<std::string_view, 3> SHELL_PROP_NODAL_TRANSVERSE_SHEAR_WORDS{"Linear", "Constant",
                                                                                         "ConstantApproximation"};

// The shear-lock avoidance (shearLocking).
enum class ShellPropNodalShearLock : std::uint8_t
{
    Avoid,  // AvoidShearLocking
    NoAvoid // NoAvoidShearLocking
};

inline constexpr std::array<std::string_view, 2> SHELL_PROP_NODAL_SHEAR_LOCK_WORDS{"AvoidShearLocking",
                                                                                   "NoAvoidShearLocking"};

// One ShellPropNodal card (SOL 700 only): the property of a shell with a thickness at each grid point, a formulation
// and the options of the explicit shell elements.
//
// Record: ShellPropNodal;id;matId;formulation;quadrature;integrationPointCount;shearFactor;referenceSurface;
//     spinCorrection;thickness1;thickness2;thickness3;thickness4;transverseShear;shearLocking
// id and matId are required. formulation is blank when the deck leaves it out: the format says the formulation then
// depends on the element that names the property (KeyHoff for a ShellQuad4, C0Triangle for a ShellTria3), which the
// card cannot know, so the card keeps the blank (`std::nullopt`) and a later step resolves it for the element. The
// format spells the triangle C0Triangle in the table of words and C0Triangle elsewhere (a letter O); both are read and
// C0Triangle is written. integrationPointCount is the number of integration points through the thickness, 1 to 5; its
// default depends on formulation (1 for a membrane, 3 for the others) and is stored resolved. shearFactor is 0.83333
// when blank. thickness1 to thickness4 are the thicknesses at the grid points, 0.0 when blank: with thickness1 blank or
// zero the thickness comes from the element. transverseShear and shearLocking are blank (no value kept) when the deck
// leaves them out: their defaults depend on formulation and on the element (BelytschkoLinTsay has NoAvoidShearLocking,
// KeyHoff has Linear and AvoidShearLocking, HughesLiu neither), and the format marks the other combinations as
// unavailable, which the card does not refuse.
struct ShellPropNodalCard
{
    static constexpr std::int32_t DEFAULT_INTEGRATION_POINT_COUNT = 3;
    static constexpr std::int32_t MEMBRANE_INTEGRATION_POINT_COUNT = 1;
    static constexpr std::int32_t MAX_INTEGRATION_POINT_COUNT = 5;
    static constexpr double DEFAULT_SHEAR_FACTOR = 0.83333;

    base::EntityId id = 0;    // unique among the properties
    base::EntityId matId = 0; // the material
    std::optional<ShellPropNodalForm> formulation;
    ShellPropNodalQuadrature quadrature = ShellPropNodalQuadrature::Gauss;
    std::int32_t integrationPointCount = DEFAULT_INTEGRATION_POINT_COUNT;
    double shearFactor = DEFAULT_SHEAR_FACTOR;
    ShellPropNodalReference referenceSurface = ShellPropNodalReference::Middle;
    ShellPropNodalSpinCorrection spinCorrection = ShellPropNodalSpinCorrection::No;
    double thickness1 = 0.0;
    double thickness2 = 0.0;
    double thickness3 = 0.0;
    double thickness4 = 0.0;
    std::optional<ShellPropNodalTransverseShear> transverseShear;
    std::optional<ShellPropNodalShearLock> shearLocking;
};

// The integrationPointCount that a blank field means for a formulation (3, and 1 for a membrane).
[[nodiscard]] constexpr std::int32_t shellPropNodalDefaultPointCount(
    const std::optional<ShellPropNodalForm>& form) noexcept
{
    return form && *form == ShellPropNodalForm::Membrane ? ShellPropNodalCard::MEMBRANE_INTEGRATION_POINT_COUNT
                                                         : ShellPropNodalCard::DEFAULT_INTEGRATION_POINT_COUNT;
}

} // namespace oor::model
