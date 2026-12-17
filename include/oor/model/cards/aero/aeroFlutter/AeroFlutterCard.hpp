#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// The flutter analysis method (method): the KMethod method, the KMethod method restricted for efficiency, the PkMethod
// method, the PkMethod method with no looping, and the sweep forms of the last two. The enumerators follow the order of
// the words.
enum class AeroFlutterMethod : std::uint8_t
{
    K,
    Ke,
    Pk,
    Pknl,
    Pks,
    Pknls
};

inline constexpr std::array<std::string_view, 6> FLUTTER_METHOD_WORDS{
    "KMethod", "KMethodEfficient", "PkMethod", "PkMethodNoLoop", "PkMethodSweep", "PkMethodNoLoopSweep"};

// The interpolation of the aerodynamic matrices (interpolationMethod): linear (the default), surface (a surface across
// Mach numbers and reduced frequencies) or termwise cubic.
enum class AeroFlutterInterpolation : std::uint8_t
{
    Linear,
    Surface,
    TermwiseCubic
};

inline constexpr std::array<std::string_view, 3> FLUTTER_INTERPOLATION_WORDS{"Linear", "Surface", "TermwiseCubic"};

// The methods whose field 7 is the largest frequency of the sweep (maxFrequency, a real); for the others it is the
// number of eigenvalues kept (eigenvalueCount, an integer).
[[nodiscard]] constexpr bool isSweepMethod(AeroFlutterMethod method) noexcept
{
    return method == AeroFlutterMethod::Pks || method == AeroFlutterMethod::Pknls;
}

// One AeroFlutter card: the data of a flutter analysis, selected by the Case Control command FlutterMethodSelection =
// id.
//
// Record: AeroFlutter;id;method;densityFactorsId;machFactorsId;reducedFreqFactorsId;interpolationMethod;
//     eigenvalueCount;maxFrequency;epsilon
// densityFactorsId, machFactorsId and reducedFreqFactorsId are the IDs of the AeroFlutterFactors cards that list the
// density ratios, the Mach numbers and the reduced frequencies. For the PkMethod methods the third list holds
// velocities, and the format calls the field detonationSpeed; the field keeps the name reducedFreqFactorsId. The
// densities are referenceDensity of the AeroUnsteadyParams card times the factor, and all combinations of the three
// lists are run except for PkMethodNoLoop and PkMethodNoLoopSweep, which pair the i-th numbers of the three lists (the
// lists must then have the same length, a rule between cards).
//
// method has no default and is required. interpolationMethod is Linear when blank. Field 7 holds an integer or a real
// by method: eigenvalueCount for KMethod, KMethodEfficient, PkMethod and PkMethodNoLoop, maxFrequency for the sweeps
// PkMethodSweep and PkMethodNoLoopSweep. Both are positive when given and their blank has the default the analysis
// computes (the number of modal degrees of freedom; the highest natural frequency). The card keeps them as two members
// and writes the one the method uses in field 7; the other must be empty (a PkMethodSweep card with an eigenvalueCount
// would read back as a maxFrequency). eigenvalueCount is 0 when blank. epsilon is the convergence parameter of the
// PkMethod methods, and the sweeps use it to cut the reduced frequency range in INT(1 / epsilon) equal intervals; it is
// 1.0E-3 when blank.
//
// The format says the surface interpolation is for the KMethod and KMethodEfficient methods and the termwise cubic one
// for the PkMethod methods: a KMethod or KMethodEfficient card with TermwiseCubic is refused. The Surface word on a
// PkMethod card means linear interpolation there and is allowed.
struct AeroFlutterCard
{
    base::EntityId id = 0;
    AeroFlutterMethod method = AeroFlutterMethod::K;
    base::EntityId densityFactorsId = 0;
    base::EntityId machFactorsId = 0;
    base::EntityId reducedFreqFactorsId = 0;
    AeroFlutterInterpolation interpolationMethod = AeroFlutterInterpolation::Linear;
    std::int32_t eigenvalueCount = 0;   // 0 when blank; only for KMethod, KMethodEfficient, PkMethod and PkMethodNoLoop
    std::optional<double> maxFrequency; // only for PkMethodSweep and PkMethodNoLoopSweep
    double epsilon = 1.0E-3;
};

} // namespace oor::model
