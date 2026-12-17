#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/matrices/directMatrixNodal/DirectMatrixNodalCard.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace oor::model
{

// One DirectMatrixAeroJInterference card: either the header of a matrix at the js-set of the aerodynamic mesh of the
// interference body of an AeroBody (the second field is the integer 0) or one column of it. Same layout as
// DirectMatrixNodal and DirectMatrixAeroJ, and a term is the same value (`DirectMatrixNodalTerm`); what differs is what
// the matrix is: DownwashMatrix, AeroPressureMatrix and the downwashes and pressures of AeroDownwash and
// AeroPressureVector for the interference elements of an AeroBody (DirectMatrixAeroJ or DirectMatrix carry those of the
// slender elements and of the other aerodynamic panel or body cards). Its points are aerodynamic mesh points, not
// structural grid points.
//
// Record:
//   DirectMatrixAeroJInterference;entryName;nodeJ;matrixShape;inputType;outputType;polarFlag;columnCount
//   DirectMatrixAeroJInterference;entryName;nodeJ;componentsJ;<terms: node;components;realValue;imaginaryValue>
// Fields 1 to 3 of a column are the name and the column; field 4 is blank and the terms (node, components, realValue,
// imaginaryValue) follow four fields at a time, wherever they fall on the continuation lines. imaginaryValue is blank
// for a real matrix (inputType 1 or 2).
struct DirectMatrixAeroJInterferenceCard
{
    std::string entryName; // upper case, up to 8 characters, the first a letter

    // The column index: nodeJ and componentsJ. nodeJ is 0 for the header card.
    base::EntityId nodeJ = 0;
    std::int32_t componentsJ = 0;

    // Header: matrixShape (1 square, 2 or 9 rectangular, 6 symmetric), inputType (1 real single, 2 real double, 3
    // complex single, 4 complex double), outputType (0 set by the system, 1 to 4 as inputType), polarFlag (0 blank:
    // real and imaginary parts; above 0: amplitude and phase), columnCount (0 blank, the number of columns of a
    // rectangular matrix with matrixShape 9).
    std::int32_t matrixShape = 9;
    std::int32_t inputType = 1;
    std::int32_t outputType = 0;
    std::int32_t polarFlag = 0;
    std::int32_t columnCount = 0;

    // Column: the terms, and whether the card carries the imaginaryValue fields (a column of a complex matrix:
    // imaginaryValue is written for every term, zero included).
    std::vector<DirectMatrixNodalTerm> terms;
    bool imaginary = false;

    [[nodiscard]] bool isHeader() const noexcept { return nodeJ == 0; }
    [[nodiscard]] bool operator==(const DirectMatrixAeroJInterferenceCard&) const noexcept = default;
};

} // namespace oor::model
