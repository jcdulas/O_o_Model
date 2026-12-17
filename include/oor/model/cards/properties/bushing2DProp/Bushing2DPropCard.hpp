#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// The bearing of a squeeze film damper (the bearingModel field): the long-bearing or the short-bearing model. The
// enumerators are numbered in the order of BUSHING_PROP_2D_SOLUTION_WORDS.
enum class Bushing2DPropSolution : std::uint8_t
{
    Long, // Long (the default)
    Short // Short
};

inline constexpr std::array<std::string_view, 2> BUSHING_PROP_2D_SOLUTION_WORDS{"Long", "Short"};

// The words that open the second line of a Bushing2DProp, in field 9.
inline constexpr std::string_view BUSHING_PROP_2D_SQUEEZE_WORD = "SqueezeFilm";
inline constexpr std::string_view BUSHING_PROP_2D_CROSS_WORD = "Cross";

// The squeeze film damper form of a Bushing2DProp: the second and third lines of the card.
//
// Record:
//   Bushing2DProp;id;stiffness11;stiffness22;damping11;damping22;mass11;mass22;secondLineOption;bearingDiameter;
//     bearingLength;bearingClearance;bearingModel;viscosity;vaporPressure;portCount;pressure1;portAngle1;pressure2;
//     portAngle2;offset1;offset2
//   Bushing2DProp;id;stiffness11;stiffness22;damping11;damping22;mass11;mass22;secondLineOption;stiffness12;
//     stiffness21;damping12;damping21;mass12;mass21
//   Bushing2DProp;id;stiffness11;stiffness22;damping11;damping22;mass11;mass22
// bearingDiameter (inner journal diameter), bearingLength (damper length), bearingClearance (radial clearance) and
// viscosity (lubricant viscosity) are required and greater than zero. vaporPressure (the vapour pressure of the
// lubricant) is a required real. bearingModel is Long when blank. portCount, the number of lubrication ports, is 1 or 2
// and has no default, so it is required. pressure1 (not negative) and portAngle1 (0.0 <= portAngle1 < 360.0) are
// required for either number of ports; pressure2 (not negative) and portAngle2 (0.0 <= portAngle2 < 360.0) are required
// for two ports and are blank (nothing) for one: a pressure2 or a portAngle2 that a one-port card gives is kept, since
// the format does not forbid it. offset1 and offset2 are 0.0 when blank. The angle is measured counterclockwise from
// the displacement x axis in the XY plane, from y in the YZ plane and from z in the XZ plane, the offsets are measured
// from nodeB relative to nodeA.
struct Bushing2DPropSqueeze
{
    double bearingDiameter = 0.0;
    double bearingLength = 0.0;
    double bearingClearance = 0.0;
    Bushing2DPropSolution bearingModel = Bushing2DPropSolution::Long;
    double viscosity = 0.0;
    double vaporPressure = 0.0;
    std::int32_t portCount = 1;
    double pressure1 = 0.0;
    double portAngle1 = 0.0;
    std::optional<double> pressure2;
    std::optional<double> portAngle2;
    double offset1 = 0.0;
    double offset2 = 0.0;

    [[nodiscard]] bool operator==(const Bushing2DPropSqueeze&) const noexcept = default;
};

// The cross coupling form of a Bushing2DProp: the second line of the card.
//
// The terms of the stiffness, damping and mass matrices outside the diagonal, [I] = ((inertia11, productInertia12),
// (inertia21, inertia22)) with I = K, B or M. The format gives them no default and no "required" mark: a blank term is
// 0.0.
struct Bushing2DPropCross
{
    double stiffness12 = 0.0;
    double stiffness21 = 0.0;
    double damping12 = 0.0;
    double damping21 = 0.0;
    double mass12 = 0.0;
    double mass21 = 0.0;

    [[nodiscard]] bool operator==(const Bushing2DPropCross&) const noexcept = default;
};

// One Bushing2DProp card (SOL 400 and the rotor dynamics): the linear and nonlinear properties of the two-dimensional
// bush Bushing2D.
//
// it is a primary property). stiffness11 and stiffness22, the nominal stiffnesses in the directions 1 and 2, are
// required; damping11 and damping22 (damping) and mass11 and mass22 (acceleration-dependent force) are 0.0 when blank.
//
// The second line may be the squeeze film damper data (SqueezeFilm) or the cross coupling terms (crossCoupling), never
// both: the card has at most one of the two options, which `check` enforces. A card with neither is the
// plain nominal form. The squeeze film option is supported by SOL 400 only (the card does not look at the solution).
struct Bushing2DPropCard
{
    base::EntityId id = 0;
    double stiffness11 = 0.0;
    double stiffness22 = 0.0;
    double damping11 = 0.0;
    double damping22 = 0.0;
    double mass11 = 0.0;
    double mass22 = 0.0;
    std::optional<Bushing2DPropSqueeze> squeeze;
    std::optional<Bushing2DPropCross> crossCoupling;
};

} // namespace oor::model
