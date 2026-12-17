#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace oor::model
{

// One term of a column of a DirectMatrixAxisym matrix: the row (a grid, scalar, fluid, pressure, free surface or extra
// point, its component and its harmonic number) and the value, real or complex.
struct DirectMatrixAxisymTerm
{
    base::EntityId point = 0;   // node<i>
    std::int32_t component = 0; // components<i>: 1 to 6 for a grid point, 0 (blank) for a scalar, fluid or extra point
    // harmonic<i>: the harmonic number of an AxisymFluidRing point (negative: sine series), else blank
    std::int32_t harmonic = 0;
    double real = 0.0;      // realValue<i>
    double imaginary = 0.0; // imaginaryValue<i> (0 for a real matrix)

    [[nodiscard]] bool operator==(const DirectMatrixAxisymTerm&) const noexcept = default;
};

// One DirectMatrixAxisym card: the matrix input of an axisymmetric analysis (a model with an AxisymFluidControl entry),
// either the header of a matrix (the second field is the integer 0) or one column of it. A matrix is a header and the
// columns that carry its name, one card each, in any order; the matrix as one object is assembled by
// `directMatrixAxisymTerms` and `directMatrixAxisymCoo` (MatrixCards.hpp).
//
// Record:
//   DirectMatrixAxisym;entryName;nodeJ;matrixShape;inputType;outputType
//   DirectMatrixAxisym;entryName;nodeJ;componentsJ;harmonicJ;<terms: node;components;harmonic;realValue;
//     imaginaryValue>
// A column entry is its first line and then one continuation line for each term: node, components, harmonic, realValue
// and imaginaryValue in the first five fields of the line (fields 9 to 13 of the card, 17 to 21 for the second term,
// and so on). imaginaryValue is blank for a real matrix (inputType 1), and harmonic for every point that is not an
// AxisymFluidRing point. The matrix terms are the harmonics: a blank harmonic is kept apart from the harmonic 0
// (`NO_HARMONIC`).
struct DirectMatrixAxisymCard
{
    static constexpr std::int32_t NO_HARMONIC = std::numeric_limits<std::int32_t>::min(); // the harmonic field is blank

    std::string entryName; // upper case, up to 8 characters, the first a letter

    // The column index: nodeJ, componentsJ and harmonicJ. nodeJ is 0 for the header card.
    base::EntityId nodeJ = 0;
    std::int32_t componentsJ = 0;
    std::int32_t harmonicJ = NO_HARMONIC;

    // Header: matrixShape (1 square, 2 rectangular, 6 symmetric), inputType (1 real, 3 complex; single precision),
    // outputType (0 set by the system, 1 real single, 2 real double, 3 complex single, 4 complex double).
    std::int32_t matrixShape = 1;
    std::int32_t inputType = 1;
    std::int32_t outputType = 0;

    // Column: the terms, and whether the card carries the imaginaryValue fields (a column of a complex matrix:
    // imaginaryValue is written for every term, zero included).
    std::vector<DirectMatrixAxisymTerm> terms;
    bool imaginary = false;

    [[nodiscard]] bool isHeader() const noexcept { return nodeJ == 0; }
    [[nodiscard]] bool operator==(const DirectMatrixAxisymCard&) const noexcept = default;
};

} // namespace oor::model
