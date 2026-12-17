#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// correctionFlag of an unbalanced load: what the corrections of the transient analysis take into account.
enum class UnbalanceCorrection : std::uint8_t
{
    None,  // None (the default)
    Mass,  // mass: the change of the total mass
    Speed, // Speed: the change of the rotor spin rate
    Both   // Both
};

// One RotorUnbalanceLoad card: a rotating unbalance load of a rotordynamic transient or frequency response analysis
// (selected by the DynamicLoadCombination command for a frequency response and the RotordynamicParams command for a
// transient one; several cards may share an id, and the set is one of the dynamic load sets).
//
// Record: RotorUnbalanceLoad;id;massTableId;mass;nodeId;directionX;directionY;directionZ;radialOffsetTableId;
//     radialOffset;angularPosition;axialOffsetTableId;axialOffset;startTimeOrFrequency;stopTimeOrFrequency;
//     correctionFlag;forcePointT1;forcePointT2;forcePointT3;forcePointR1;forcePointR2;forcePointR3;
//     massCorrectionPointT1;massCorrectionPointT2;massCorrectionPointT3;massCorrectionPointR1;massCorrectionPointR2;
//     massCorrectionPointR3;speedCorrectionPoint1;speedCorrectionPoint2;speedCorrectionPoint3
// mass, radialOffset and axialOffset are a real (a constant) or an integer (the ID of a TableDynamic that gives the
// value as a function of time or frequency): each lives in two members, `...TableId` and the real, at most one of them
// set. Acceleration blank radialOffset is 1.0 and a blank axialOffset 0.0. The lines of the ExtraPoints that output the
// forces are optional; the points are kept in the order forcePointT1..3, forcePointR1..3, massCorrectionPointT1..3,
// massCorrectionPointR1..3, speedCorrectionPoint1..3 (0 is blank), and written line by line from the first one in use.
struct RotorUnbalanceLoadCard
{
    static constexpr int EXTRA_POINT_COUNT = 15;

    base::EntityId id = 0;
    base::EntityId massTableId = 0;
    double mass = 0.0;
    base::EntityId nodeId = 0;
    std::array<double, 3> direction{
        0.0, 0.0, 0.0}; // directionX, directionY, directionZ: the vector from Node that defines the angle
    base::EntityId radialOffsetTableId = 0;
    double radialOffset = 1.0;
    double angularPosition = 0.0; // the angular position of the mass, in degrees
    base::EntityId axialOffsetTableId = 0;
    double axialOffset = 0.0;
    double startTimeOrFrequency = 0.0;     // the start time or frequency
    double stopTimeOrFrequency = 999999.0; // the stop time or frequency
    UnbalanceCorrection correctionFlag = UnbalanceCorrection::None;
    std::array<base::EntityId, EXTRA_POINT_COUNT> extraPoints{};
};

} // namespace oor::model
