#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One TableMaterialPolynomial card: a polynomial for material properties, y = sum of coefficient<i> * ((x -
// abscissaShift) / abscissaScale)^i for i = 0 to N, where x is first brought into [abscissaMinimum, abscissaMaximum].
//
// Record: TableMaterialPolynomial;id;abscissaShift;abscissaScale;abscissaMinimum;abscissaMaximum;
//     <coefficients: coefficient>
// The coefficients follow each other from field 9, over as many continuation lines as needed, and the word tableEnd
// ends the table. abscissaScale is not zero and abscissaMinimum is below abscissaMaximum.
//
// A negative id makes the table a thermal strain table rather than a coefficient of thermal expansion table for the
// IsoMatTemperature, AnisoMat2DTemperature and OrthoMat2DTemperature cards that refer to it: the ID is kept as written,
// and it is not zero. The format multiplies the function by a factor z that comes from the MAT entry that
// uses the table; the table alone is the function without it.
struct TableMaterialPolynomialCard
{
    base::EntityId id = 0;
    double abscissaShift = 0.0; // the table parameters
    double abscissaScale = 1.0;
    double abscissaMinimum = 0.0;
    double abscissaMaximum = 1.0;
    std::vector<double> coefficients; // coefficients, coefficient1, ...
};

} // namespace oor::model
