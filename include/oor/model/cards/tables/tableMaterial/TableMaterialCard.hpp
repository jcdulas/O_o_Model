#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/tables/TableSupport.hpp"

#include <vector>

namespace oor::model
{

// One TableMaterial card: a function y(x) for material properties (of temperature), given by points.
//
// Record: TableMaterial;id;xAxisKind;yAxisKind;<points: x;y>
// The points follow each other from field 9, two fields each, over as many continuation lines as needed, and the word
// tableEnd ends the table. x is ascending or descending; a repeated x makes a jump. Between the points the function is
// linear, in the logarithm of x when xAxisKind is Logarithmic and in the logarithm of y when yAxisKind is Logarithmic,
// and outside it carries on from the two first or the two last points.
//
// A negative id makes the table a thermal strain table rather than a coefficient of thermal expansion table for the
// IsoMatTemperature, AnisoMat2DTemperature and OrthoMat2DTemperature cards that refer to it: the ID is kept as written,
// and it is not zero. xAxisKind and yAxisKind are only used for S-N curves; the card keeps them in any case.
//
// A pair that has Skip in a field is not kept: the card does not keep what the program ignores.
struct TableMaterialCard
{
    base::EntityId id = 0;
    TableAxis xAxisKind = TableAxis::Linear;
    TableAxis yAxisKind = TableAxis::Linear;
    std::vector<double> x;
    std::vector<double> y;
};

} // namespace oor::model
