#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// The unit systems that IgnitionGrowthStateEquation names in inputUnits (the system the inputs are written in) and
// outputUnits (the system the parameters are converted to): centimeter-gram-microsecond, SiUnits, metric (cm, g, s),
// imperial (inch, slug, s) and millimeter-milligram-microsecond. The format spells the first word CCGMS and the last
// MMMG in the list of inputUnits, and CentimeterGramMicrosecond and MillimeterMilligramMicrosecond in the list of
// outputUnits and in its table of units: the card knows the second spellings.
enum class IgnitionGrowthStateEquationUnitSystem : std::uint8_t
{
    Cgms,
    Si,
    Metric,
    Imperial,
    Mmmgs
};
inline constexpr std::array<std::string_view, 5> IGNITION_GROWTH_UNIT_WORDS{
    "CentimeterGramMicrosecond", "SiUnits", "MetricUnits", "ImperialUnits", "MillimeterMilligramMicrosecond"};

// The explosives of the database that explosiveDatabase selects: PBX-9404 (two versions), TriaminotrinitrobenzeneData,
// PETN, cast TNT, the LANL and the military component B, and LX-17. No (not used) is the default.
enum class IgnitionGrowthStateEquationDatabase : std::uint8_t
{
    NotUsed,
    Pbx9404A,
    Tatb,
    Petn,
    CastTnt,
    LanlCompB,
    MilitaryCompB,
    Pbx9404B,
    Lx17
};
inline constexpr std::array<std::string_view, 9> IGNITION_GROWTH_DATABASE_WORDS{"No",
                                                                                "Explosive94A",
                                                                                "TriaminotrinitrobenzeneData",
                                                                                "PentaShape",
                                                                                "TrinitrotolueneData",
                                                                                "LengthCompressionB",
                                                                                "MassCompressionB",
                                                                                "Explosive94B",
                                                                                "InsensitiveExplosive17"};

// The defaults of the format (static: a blank field and the default are the same card).
inline constexpr double IGNITION_GROWTH_BURN_EXPONENT_X_DEFAULT = 2.0 / 9.0;
inline constexpr double IGNITION_GROWTH_BURN_EXPONENT_Y_DEFAULT = 2.0 / 3.0;
inline constexpr double IGNITION_GROWTH_DENSITY_EXPONENT_DEFAULT = 0.4;
inline constexpr double IGNITION_GROWTH_PRESSURE_TOLERANCE_DEFAULT = 1.0E-6;
inline constexpr int IGNITION_GROWTH_MAX_ITERATIONS_DEFAULT = 16;

// One IgnitionGrowthStateEquation card (SOL 700): the ignition and growth equation of state of a high explosive, with
// its reaction rate: a JWL form for the unreacted explosive (the constants end in E), another for the reaction products
// (the constants end in P), and the rate that turns one into the other. An EulerMat names it in its id field.
//
// Record: IgnitionGrowthStateEquation;id;inputUnits;explosiveDatabase;outputUnits;unreactedA;unreactedB;unreactedR1;
//     unreactedR2;unreactedOmega;ignitionCoefficient;growthCoefficient;ignitionDensityCoefficient;productA;productB;
//     productR1;productR2;productOmega;burnExponentX;burnExponentY;pressureExponent;densityExponent;chemicalEnergy;
//     pressureTolerance;maxIterations
// explosiveDatabase names an explosive of the database (anything but No): the values of the database then replace
// everything given in fields 10 to 29, so in that form the card may leave them blank (and the card keeps what is
// written there). With explosiveDatabase = No, or blank, the fifteen constants unreactedA to productOmega,
// pressureExponent and chemicalEnergy are required: they are std::optional here so that the database form can leave
// them out, and check reports the first one missing. burnExponentX, burnExponentY, densityExponent, pressureTolerance
// and maxIterations have the defaults above (the format prints burnExponentX as 2/9 and burnExponentY as 2/3), stored
// resolved. The format gives no range for the constants (the database has a negative unreactedB), so only
// pressureTolerance and maxIterations must be positive. inputUnits is the system the inputs are written in. The format
// needs it only to convert (outputUnits): with a database the data are in the CentimeterGramMicrosecond system and
// inputUnits is not needed, but an outputUnits without a database needs it, so a card with an outputUnits, no
// inputUnits and explosiveDatabase = No is refused. The density that the material of an EulerMat gives is read in the
// unit system of inputUnits, and with a database the density is the one of the database; none of this is checked here.
struct IgnitionGrowthStateEquationCard
{
    base::EntityId id = 0; // unique among the equations of state
    std::optional<IgnitionGrowthStateEquationUnitSystem> inputUnits;
    IgnitionGrowthStateEquationDatabase explosiveDatabase = IgnitionGrowthStateEquationDatabase::NotUsed;
    std::optional<IgnitionGrowthStateEquationUnitSystem> outputUnits;
    std::optional<double> unreactedA; // constants ignitionDensityCoefficient, B, densityExponent1, densityExponent2 and
                                      // omega of the unreacted explosive
    std::optional<double> unreactedB;
    std::optional<double> unreactedR1;
    std::optional<double> unreactedR2;
    std::optional<double> unreactedOmega;
    std::optional<double> ignitionCoefficient;        // first ignition coefficient
    std::optional<double> growthCoefficient;          // second ignition coefficient
    std::optional<double> ignitionDensityCoefficient; // density ignition coefficient
    std::optional<double> productA; // constants ignitionDensityCoefficient, B, densityExponent1, densityExponent2 and
                                    // omega of the reaction products
    std::optional<double> productB;
    std::optional<double> productR1;
    std::optional<double> productR2;
    std::optional<double> productOmega;
    double burnExponentX = IGNITION_GROWTH_BURN_EXPONENT_X_DEFAULT;    // surface burning exponent
    double burnExponentY = IGNITION_GROWTH_BURN_EXPONENT_Y_DEFAULT;    // surface burning exponent
    std::optional<double> pressureExponent;                            // pressure exponent
    double densityExponent = IGNITION_GROWTH_DENSITY_EXPONENT_DEFAULT; // relative density exponent
    std::optional<double> chemicalEnergy;                              // chemical energy of the explosive per unit mass
    double pressureTolerance = IGNITION_GROWTH_PRESSURE_TOLERANCE_DEFAULT; // tolerance of the pressure equilibrium
                                                                           // iterations, greater than zero
    int maxIterations =
        IGNITION_GROWTH_MAX_ITERATIONS_DEFAULT; // most iterations of the pressure equilibrium, greater than zero
};

} // namespace oor::model
