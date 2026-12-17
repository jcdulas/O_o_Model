#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One FreqModeFractions card: fractions of the modal frequencies of a range (modal frequency response).
//
// Record: FreqModeFractions;id;frequency1;frequency2;<fractions: fraction>
// The excitation frequencies are fractions<i> * fN for every modal frequency fN in [frequency1, frequency2], those
// outside [frequency1, frequency2] dropped. The fractions follow each other from field 4 over as many continuation
// lines as needed, in the order written.
struct FreqModeFractionsCard
{
    base::EntityId id = 0;
    double frequency1 = 0.0;    // the lower bound of the range, in cycles per unit time
    double frequency2 = 1.0E20; // the upper bound
    std::vector<double> fractions;
};

} // namespace oor::model
