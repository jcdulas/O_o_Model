#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/loads/ElementRuns.hpp"

#include <array>
#include <cmath>
#include <limits>
#include <vector>

namespace oor::model
{

// One LineElemTemperatureLoad card: the temperature field of one-dimensional elements (Bar2, Beam2, CurvedBeam2, Rod2,
// Tube2, Rod2InlineSection).
//
// Record: LineElemTemperatureLoad;id;elemId1;temperatureA;temperatureB;gradientYA;gradientYB;gradientZA;gradientZB;
//     temperatureCA;temperatureDA;temperatureEA;temperatureFA;temperatureCB;temperatureDB;temperatureEB;
//     temperatureFB;<elements: elemId>
// The list of elements may hold ranges (elemId2;Through;elemId3).
// The elements are elemId1, then the second continuation lines, kept as written: single elements and Through ranges.
//
// temperatureA and temperatureB (the temperatures of the neutral axis at the two ends) and the four gradients are 0.0
// when blank. The eight point temperatures (C, D, E, F at end A, then at end B) are for stress recovery of bars and
// beams: when none is given the program assumes linear gradients, so the card keeps them as NaN; when at least one is
// given the blank ones take temperatureA (end A) or temperatureB (end B), so they are stored resolved and the eight are
// always written.
struct LineElemTemperatureLoadCard
{
    static constexpr double NO_POINT_TEMPERATURE = std::numeric_limits<double>::quiet_NaN();

    base::EntityId id = 0;
    double temperatureA = 0.0;
    double temperatureB = 0.0;
    std::array<double, 2> gradientY{0.0, 0.0}; // gradientYA, gradientYB
    std::array<double, 2> gradientZ{0.0, 0.0}; // gradientZA, gradientZB
    std::array<double, 4> pointsA{NO_POINT_TEMPERATURE, NO_POINT_TEMPERATURE, NO_POINT_TEMPERATURE,
                                  NO_POINT_TEMPERATURE}; // temperatureCA, temperatureDA, temperatureEA, temperatureFA
    std::array<double, 4> pointsB{NO_POINT_TEMPERATURE, NO_POINT_TEMPERATURE, NO_POINT_TEMPERATURE,
                                  NO_POINT_TEMPERATURE}; // temperatureCB, temperatureDB, temperatureEB, temperatureFB
    std::vector<ElementRun> elements;                    // the first one is elemId1, a single element

    // True when the card has point temperatures (all eight are then numbers).
    [[nodiscard]] bool hasPointTemperatures() const noexcept
    {
        for (const double value : pointsA)
        {
            if (!std::isnan(value))
                return true;
        }
        for (const double value : pointsB)
        {
            if (!std::isnan(value))
                return true;
        }
        return false;
    }
};

} // namespace oor::model
