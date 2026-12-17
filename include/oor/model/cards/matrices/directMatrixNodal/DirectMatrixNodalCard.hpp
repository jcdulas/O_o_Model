#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace oor::model
{

// One term of a column of a DirectMatrixNodal matrix: the row (a grid, scalar or extra point and a component) and the
// value, real or complex (`imaginary` is the second part, or the phase when the header says polarFlag).
struct DirectMatrixNodalTerm
{
    base::EntityId point = 0;   // node<i>
    std::int32_t component = 0; // components<i>: 1 to 6 for a grid point, 0 (blank) for a scalar or extra point
    double real = 0.0;          // realValue<i>
    double imaginary = 0.0;     // imaginaryValue<i> (0 for a real matrix)

    [[nodiscard]] bool operator==(const DirectMatrixNodalTerm&) const noexcept = default;
};

// One DirectMatrixNodal card: either the header of a matrix (the second field is the integer 0) or one column of it.
// realValue matrix is a header and the columns that carry its name, one card each, in any order after it; the matrix as
// one object (the terms of every column, in COO form) is assembled by `directMatrixNodalTerms` and
// `directMatrixNodalCoo` (MatrixCards.hpp).
//
// Record:
//   DirectMatrixNodal;entryName;nodeJ;matrixShape;inputType;outputType;polarFlag;columnCount
//   DirectMatrixNodal;entryName;nodeJ;componentsJ;<terms: node;components;realValue;imaginaryValue>
// Fields 1 to 3 of a column are the name and the column; field 4 is blank and the terms (node, components, realValue,
// imaginaryValue) follow four fields at a time, wherever they fall on the continuation lines. imaginaryValue is blank
// for a real matrix (inputType 1 or 2). columnCount is read for every form (the format uses it for matrixShape 9): it
// is kept for every form.
struct DirectMatrixNodalCard
{
    std::string entryName; // upper case, up to 8 characters, the first a letter

    // The column index: nodeJ and componentsJ. nodeJ is 0 for the header card.
    base::EntityId nodeJ = 0;
    std::int32_t componentsJ = 0;

    // Header: matrixShape (1 square, 2 or 9 rectangular, 6 symmetric), inputType (1 real single, 2 real double, 3
    // complex single, 4 complex double), outputType (0 set by the system, 1 to 4 as inputType), polarFlag (0 blank:
    // real and imaginary parts; above 0: amplitude and phase), columnCount (0 blank).
    std::int32_t matrixShape = 6;
    std::int32_t inputType = 1;
    std::int32_t outputType = 0;
    std::int32_t polarFlag = 0;
    std::int32_t columnCount = 0;

    // Column: the terms, and whether the card carries the imaginaryValue fields (a column of a complex matrix:
    // imaginaryValue is written for every term, zero included).
    std::vector<DirectMatrixNodalTerm> terms;
    bool imaginary = false;

    [[nodiscard]] bool isHeader() const noexcept { return nodeJ == 0; }
    [[nodiscard]] bool operator==(const DirectMatrixNodalCard&) const noexcept = default;
};

} // namespace oor::model
