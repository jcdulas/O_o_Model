#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>
#include <utility>
#include <vector>

namespace oor::model
{

// The window function applied to each block of the time signal (the window field).
enum class TimeToSpectrumWindow : std::uint8_t
{
    Hanning,
    None
};
inline constexpr std::array<std::string_view, 2> TIME_TO_SPECTRUM_WINDOW_WORDS{"HanningWindow", "None"};

enum class TimeToSpectrumFileFormat : std::uint8_t
{
    Csv,
    LoadHistoryFile
};
inline constexpr std::array<std::string_view, 2> TIME_TO_SPECTRUM_FILE_FORMAT_WORDS{"CommaSeparatedFile",
                                                                                    "LoadHistoryFile"};

// One record of the Event lines: an event, the length of its window and the overlap of two windows.
struct TimeToSpectrumEvent
{
    // the number of the event: the tableId of a FatigueLoad of historyKind SpectralDensityLoad (not a FatigueEvent
    // number)
    base::EntityId eventId = 0;
    double length = 0.0;        // sliceTimes<i>: the length of the window in time
    double overlap = 0.0;       // the overlap (positive) or gap (negative) of two windows in time, 0.0 when blank

    [[nodiscard]] bool operator==(const TimeToSpectrumEvent&) const noexcept = default;
};

// One record of the Delete lines: the portions of the time signal of an event that are deleted before the transform, up
// to three (start, end) pairs of times.
struct TimeToSpectrumDeletion
{
    base::EntityId eventId = 0; // an event of the Event lines
    std::vector<std::pair<double, double>> intervals;

    [[nodiscard]] bool operator==(const TimeToSpectrumDeletion&) const noexcept = default;
};

// One pair of the Map lines: the subcase of a transfer function and the channel of the file of its load.
struct TimeToSpectrumChannel
{
    int loadCaseId = 0;
    int channel = 0;

    [[nodiscard]] bool operator==(const TimeToSpectrumChannel&) const noexcept = default;
};

// One TimeToSpectrum card (SOL 108 and 111): the conversion of time histories to power spectral densities, the Fast
// Fourier Transformation that a random vibration fatigue analysis uses when its loads are given as time signals.
//
// Record: TimeToSpectrum;id;samplingRate;window;fileFormat;meanStress;skipCount;<keyed sections>
//   Event;<events: eventId;sliceTime;sliceDuration>
//   Delete;<deletions: eventId;sliceStart1;sliceEnd1;sliceStart2;sliceEnd2;sliceStart3;sliceEnd3>
//   Map;<channels: loadCaseId;channel>
// Each section starts with its keyword in field 2 of a line and goes on over the lines below it that have a blank field
// 2 (a free format deck keeps the commas of the empty fields). Event is required and
// appears once; Delete and Map are optional and appear once. The sections are written in that order.
//
// Defaults (static, stored resolved, left blank by the writer): window HanningWindow, fileFormat CSV, meanStress No,
// skipCount 0, and a blank overlap is 0.0. samplingRate has no default. An event number of a Delete line must be one of
// the Event lines, the pairs of a Delete record are filled in order and in increasing time (format: t1 <= t2 <= t3 < t4
// ...), and the subcases and the channels of the Map lines increase.
//
// The card names no other card: eventIds<i> is the number of the event, which is the tableId of a FatigueLoad (and so
// the number of a UserFileName), and loadCaseIds<i> a subcase, so none is a reference. The ID is unique among the
// TimeToSpectrum cards (IdSpace::PerCardType, category Other: a FatigueOutput command of the Case Control selects it).
struct TimeToSpectrumCard
{
    base::EntityId id = 0;
    double samplingRate = 0.0; // samples per second
    TimeToSpectrumWindow window = TimeToSpectrumWindow::Hanning;
    TimeToSpectrumFileFormat format = TimeToSpectrumFileFormat::Csv;
    bool meanStress = false; // meanStress Yes: the mean of each signal is calculated (and not used)
    int skipCount = 0;       // the header lines of a CSV file to skip
    std::vector<TimeToSpectrumEvent> events;
    std::vector<TimeToSpectrumDeletion> deletions;
    std::vector<TimeToSpectrumChannel> channels;
};

} // namespace oor::model
