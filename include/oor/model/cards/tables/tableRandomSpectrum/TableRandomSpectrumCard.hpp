#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/tables/TableSupport.hpp"

#include <vector>

namespace oor::model
{

// One TableRandomSpectrum card: a power spectral density as a function of frequency, G(F), for random analysis
// (referenced by the RandomSpectralDensity cards).
//
// Record: TableRandomSpectrum;id;xAxisKind;yAxisKind;<points: x;y>
// The points follow each other from field 9, two fields each, over as many continuation lines as needed, and the word
// tableEnd ends the table. f is ascending or descending; a repeated f makes a jump. Between the points the function is
// linear, in the logarithm of f when xAxisKind is Logarithmic and in the logarithm of g when yAxisKind is Logarithmic.
// A pair that has Skip in a field is not kept.
struct TableRandomSpectrumCard
{
    base::EntityId id = 0;
    TableAxis xAxisKind = TableAxis::Linear;
    TableAxis yAxisKind = TableAxis::Linear;
    std::vector<double> x; // the frequencies
    std::vector<double> y; // the power spectral densities
};

} // namespace oor::model
