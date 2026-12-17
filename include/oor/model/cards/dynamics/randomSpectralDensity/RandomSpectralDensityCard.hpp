#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One RandomSpectralDensity card: a power spectral density factor of a random analysis (selected by
// RandomAnalysisSelection in Case Control; several RandomSpectralDensity and RandomTimeLags cards share a set ID).
//
// Record: RandomSpectralDensity;id;subcaseJ;subcaseK;realPart;imaginaryPart;tableId
// The cross spectrum of the loads of subcases subcaseJ and subcaseK is S(F) = (realPart + i imaginaryPart) G(F), where
// G is the table tableId (TableRandomSpectrum or TableGustSpectrum), or 1.0 when tableId is blank. For an auto spectrum
// (subcaseJ = subcaseK) realPart must be greater than zero and imaginaryPart zero. A blank realPart or imaginaryPart is
// 0.0 (the format gives no default).
struct RandomSpectralDensityCard
{
    base::EntityId id = 0;
    std::int32_t subcaseJ = 0; // the subcase of the excited load set
    std::int32_t subcaseK = 0; // the subcase of the applied load set (subcaseK >= subcaseJ)
    double realPart = 0.0;
    double imaginaryPart = 0.0;
    base::EntityId tableId = 0; // the TableRandomSpectrum or TableGustSpectrum that gives G(F); 0 is blank
};

} // namespace oor::model
