#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace oor::model
{

// What kind of load a FatigueLoad defines (its historyKind field). A blank historyKind (no value here) is the table of
// SOL 101 and 103: the tableId names a TableFatigueHistory or a TableDynamic.
enum class FatigueLoadType : std::uint8_t
{
    Db,                  // SOL 101, 103: the load history is in a data acquisition file, tableId names a UserFileName
    DataAcquisitionFile, // the same
    LoadHistoryFile,     // the load history is a channel of a load history file, tableId names a UserFileName
    Const,               // a constant amplitude cycle between two peaks (scaleFactor is the first, offset the second)
    Psd,                 // SOL 108, 111: random loading, loadCaseId names RandomSpectralDensity cards
    Sine,                // SOL 108, 111: sine waves or a sine sweep, from the DeterministicLoad and SweepLoad lines
    Narrow,              // SOL 108, 111: narrow band blocks, from the DeterministicLoad line
    Static               // a static offset, from a subcase (SOL 101, 103) or an binary result file (SOL 108, 111)
};
inline constexpr std::array<std::string_view, 8> FATIGUE_LOAD_TYPE_WORDS{
    "Decibel",  "DataAcquisitionFile", "LoadHistoryFile", "ConstantLoad", "SpectralDensityLoad",
    "SineLoad", "NarrowBand",          "Static"};

// The longest name of an equivalent unit: fields 4 to 9 of the line, 48 characters.

// The "Units" line of the format of SOL 101 and 103: the equivalent unit the life is reported in.
struct FatigueLoadUnits
{
    double equivalentUnits = 1.0; // the number of equivalent units of one repeat
    std::string name;             // equivalentUnitName, empty when blank (the solver then writes "Repeats")

    [[nodiscard]] bool operator==(const FatigueLoadUnits&) const noexcept = default;
};

// One sine wave (historyKind SineLoad) or narrow band block (historyKind NarrowBand) of the "DeterministicLoad" line.
struct FatigueLoadTone
{
    double frequency = 0.0; // bandFrequency<i>: the frequency of the wave, or the centre frequency of the band
    double height =
        0.0; // bandAmplitude<i>: the peak amplitude of the wave, or Hi: the height of the band in stress squared per Hz
    std::optional<double> width; // bandWidth<i>: the width of a narrow band, blank for a sine wave

    [[nodiscard]] bool operator==(const FatigueLoadTone&) const noexcept = default;
};

// The type of a sine sweep: linear in Hz (the default), in decibels or in octaves.
enum class FatigueLoadSweepType : std::uint8_t
{
    Hz,
    Db,
    Oct
};
inline constexpr std::array<std::string_view, 3> FATIGUE_LOAD_SWEEP_TYPE_WORDS{"FreqInHertz", "Decibel", "Octave"};

// What a sweep or a frequency response is expressed in (transferFunctionQuantity and loadQuantity): acceleration,
// velocity, displacement or force.
enum class FatigueLoadQuantity : std::uint8_t
{
    Acceleration,
    Velocity,
    Displacement,
    Force
};
inline constexpr std::array<std::string_view, 4> FATIGUE_LOAD_QUANTITY_WORDS{"Acceleration", "Velocity", "Displacement",
                                                                             "Force"};

// The "sweep" line and the line after it (SOL 108 and 111, historyKind SineLoad).
struct FatigueLoadSweep
{
    double firstFrequency = 0.0;                          // sweepStartFrequency
    double firstHeight = 0.0;                             // sweepStartAmplitude
    double lastFrequency = 0.0;                           // sweepEndFrequency<n>
    double lastHeight = 0.0;                              // sweepEndAmplitude<n>
    FatigueLoadSweepType type = FatigueLoadSweepType::Hz; // sweepKind
    int count = 50;                                       // sweepNumber: the number of sine waves is one more
    double rate = 0.0;                                    // sweepRate: per second, in the unit of the type
    int passes = 0;                                       // sweepCount
    FatigueLoadQuantity frfUnit = FatigueLoadQuantity::Acceleration;  // transferFunctionQuantity
    FatigueLoadQuantity loadUnit = FatigueLoadQuantity::Acceleration; // loadQuantity

    [[nodiscard]] bool operator==(const FatigueLoadSweep&) const noexcept = default;
};

// One FatigueLoad card: a cyclic loading variation of a fatigue analysis (a load history of a pseudo-static analysis,
// SOL 101, of a modal one, SOL 103, or a random, sine, narrow band or static load of a random vibration analysis, SOL
// 108 and 111). A FatigueEvent groups the FatigueLoads of an event.
//
// Record: FatigueLoad;id;tableId;loadCaseId;referenceLoadMagnitude;scaleFactor;offset;historyKind;channel;
//     <keyed sections>
//   Units;equivalentUnits;equivalentUnitName
//   DeterministicLoad;<bands: bandFrequency;bandAmplitude;bandWidth>
//   SweepLoad;sweepStartFrequency;sweepStartAmplitude;sweepEndFrequency;sweepEndAmplitude;sweepKind;sweepNumber;
//     sweepRate;sweepCount;transferFunctionQuantity;loadQuantity
// The two formats have the same first fields at the same places (SOL 108 leaves referenceLoadMagnitude and channel
// blank and has no channel) and are told apart by what follows: a Units line is the format of SOL 101 and 103, a
// DeterministicLoad or SweepLoad line the format of SOL 108 and 111, and a card with both kinds is refused. The card
// holds the union, so the blank referenceLoadMagnitude of a card of SOL 108 reads as the default 1.0 that the format
// gives it.
//
// Defaults. referenceLoadMagnitude 1.0 and scaleFactor/MAX 1.0 are static. The default of offset/MIN is 0.0, and -1.0
// when historyKind is ConstantLoad (the second peak of a constant amplitude cycle): it depends on historyKind, so it is
// stored resolved and always written (the format is not consistent about the offset of SOL 108, 1.0 or 0.0; the SOL 101
// value is kept). historyKind is absent when blank. tableId is blank (0) when the type needs none; the format asks for
// it when the historyKind is blank, Decibel, a data acquisition file or the load history file word. loadCaseId is any
// integer: a subcase or a mode number, 0 (a constant offset), -1 or -2 (the correlation of several SpectralDensityLoad
// inputs).
//
// What tableId names depends on historyKind (the reference follows it): a blank historyKind names a TableFatigueHistory
// (a TableDynamic is allowed by the format too, which the FatigueTable target does not find: the card reads and writes
// it all the same), Decibel, a data acquisition file, the load history file word, Static and SpectralDensityLoad a
// UserFileName; for the other types the field is blank or ignored and is not a reference. loadCaseId names the
// RandomSpectralDensity cards (the RandomSet target) when historyKind is SpectralDensityLoad and it is positive.
//
// The ID is unique among the FatigueLoad cards (IdSpace::PerCardType, the category FatigueLoad that a FatigueEvent
// names).
struct FatigueLoadCard
{
    base::EntityId id = 0;
    base::EntityId tableId = 0; // 0 when blank
    int loadCaseId = 0;
    double referenceLoadMagnitude = 1.0;
    double scaleFactor = 1.0; // scaleFactor, or MAX of a constant amplitude cycle
    double offset =
        0.0; // offset, or MIN of a constant amplitude cycle (resolved: -1.0 for historyKind ConstantLoad when blank)
    std::optional<FatigueLoadType> type;
    base::EntityId channel = 0; // the channel of a load history file, 0 when blank
    std::optional<FatigueLoadUnits> units;
    std::vector<FatigueLoadTone> tones;
    std::optional<FatigueLoadSweep> sweep;
};

} // namespace oor::model
