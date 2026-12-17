#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace oor::model
{

// One interval of an EulerMeshBias card: the planes of the Euler mesh between its begin coordinate and the begin
// coordinate of the next interval (or the end of the mesh box, for the last one) get a graded spacing. The spacing is
// described by two of the four quantities intervalGrowth, intervalElemCount, intervalStartSize and intervalEndSize, or
// by intervalElemCount alone (equal spacing); a blank stays blank (None in Python).
struct EulerMeshBiasInterval
{
    std::optional<double> begin; // intervalStart<i>: the begin coordinate
    std::optional<double>
        growth; // intervalGrowth<i>: the ratio of the first element size to the last, greater than zero
    std::optional<std::int32_t>
        count;                       // intervalElemCount<i>: the number of elements in the interval, greater than zero
    std::optional<double> startSize; // intervalStartSize<i>: the element size at the begin, greater than zero
    std::optional<double> endSize;   // intervalEndSize<i>: the element size at the end, greater than zero

    [[nodiscard]] bool operator==(const EulerMeshBiasInterval&) const noexcept = default;
};

// One EulerMeshBias card (SOL 700): the variation of the element size of an Euler mesh along one direction, which the
// biasIdX, biasIdY or biasIdZ of an EulerMeshGenerator names. The mesh is a set of planes; the card says where they
// are, interval by interval. EulerMeshBias is also the name of a parameter of the contact entries (ContactTable,
// ContactPairGeomParams, ContactParams), which is another thing: this is the Bulk Data entry of the EulerMeshGenerator.
//
// Record: EulerMeshBias;id;<intervals: intervalStart;intervalGrowth;intervalElemCount;intervalStartSize;
//     intervalEndSize>
// The intervals follow the id on continuation lines and there is no limit on their number: the card keeps them in order
// and writes them back one per line. The format gives seven ways to describe the spacing of an interval: intervalGrowth
// and intervalElemCount; intervalStartSize and intervalEndSize; intervalStartSize and intervalElemCount;
// intervalEndSize and intervalElemCount; intervalGrowth and intervalStartSize; intervalGrowth and intervalEndSize;
// intervalElemCount alone. The check accepts exactly those, so the other two quantities of the interval are blank. The
// begin coordinate of the first interval is the intervalStart0 of the EulerMeshGenerator and may be left blank, which
// is why intervalStart<i> is optional: the format field list also gives 0.0 as a default, but that value would not be
// the mesh origin, so a blank is kept blank. The end of an interval is the begin of the next one, so given begin
// coordinates must increase.
struct EulerMeshBiasCard
{
    base::EntityId id = 0; // unique among the EulerMeshBias cards
    std::vector<EulerMeshBiasInterval> intervals;
};

} // namespace oor::model
