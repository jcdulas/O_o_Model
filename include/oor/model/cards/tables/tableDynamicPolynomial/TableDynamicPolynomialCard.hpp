#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One TableDynamicPolynomial card: a polynomial for dynamic loads, y = sum of coefficient<i> * ((x - abscissaShift) /
// abscissaScale)^i for i = 0 to N, where x is first brought into [abscissaMinimum, abscissaMaximum].
//
// Record: TableDynamicPolynomial;id;abscissaShift;abscissaScale;abscissaMinimum;abscissaMaximum;
//     <coefficients: coefficient>
// The coefficients follow each other from field 9, over as many continuation lines as needed, and the word tableEnd
// ends the table. abscissaScale is not zero and abscissaMinimum is below abscissaMaximum.
struct TableDynamicPolynomialCard
{
    base::EntityId id = 0;
    double abscissaShift = 0.0; // the table parameters
    double abscissaScale = 1.0;
    double abscissaMinimum = 0.0;
    double abscissaMaximum = 1.0;
    std::vector<double> coefficients; // coefficients, coefficient1, ...
};

} // namespace oor::model
