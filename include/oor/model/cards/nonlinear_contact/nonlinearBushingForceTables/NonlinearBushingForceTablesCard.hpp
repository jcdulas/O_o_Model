#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// How the 6 x 6 matrix of force tables of a NonlinearBushingForceTables is given (the form field). The enumerators are
// numbered in the order of NONLINEAR_BUSH_FORM_WORDS.
enum class BushingForm : std::uint8_t
{
    Symmetric, // SymmetricForm (the default): the terms on and under the diagonal
    Diagonal,  // DiagonalForm: the six terms of the diagonal
    Asymmetric // AsymmetricForm: all 36 terms
};

inline constexpr std::array<std::string_view, 3> NONLINEAR_BUSH_FORM_WORDS{"SymmetricForm", "DiagonalForm",
                                                                           "AsymmetricForm"};

// The rows and columns of the matrix of a NonlinearBushingForceTables: the six degrees of freedom of a grid point.
inline constexpr std::size_t BUSHING_MATRIX_SIZE = 6;

// Whether the form has a term in row `row` and column `column` (both from 0): every term for AsymmetricForm, the terms
// of the lower triangle (the diagonal included) for SymmetricForm, the diagonal for DiagonalForm.
[[nodiscard]] constexpr bool bushingTermIsUsed(BushingForm form, std::size_t row, std::size_t column) noexcept
{
    switch (form)
    {
    case BushingForm::Asymmetric:
        return true;
    case BushingForm::Symmetric:
        return column <= row;
    case BushingForm::Diagonal:
        break;
    }
    return column == row;
}

// The field of the card (field 1 is the id) that holds the term of row `row` and column `column` (from 0), whose term
// the form has. The first line of the card holds id, form, minimumFreq and maximumFreq and the matrix starts on the
// second line (field 9). AsymmetricForm and SymmetricForm put the term Pij of row i and column j in column j of the
// line of the row i, so the triangle of SymmetricForm is the lower left half of the grid of AsymmetricForm;
// DiagonalForm puts the six diagonal terms termTable11 to termTable66 on the first matrix line.
[[nodiscard]] constexpr int bushingTermField(BushingForm form, std::size_t row, std::size_t column) noexcept
{
    constexpr int FIRST_MATRIX_FIELD = 9;
    constexpr int FIELDS_PER_LINE = 8;
    if (form == BushingForm::Diagonal)
        return FIRST_MATRIX_FIELD + static_cast<int>(row);
    return FIRST_MATRIX_FIELD + FIELDS_PER_LINE * static_cast<int>(row) + static_cast<int>(column);
}

// One NonlinearBushingForceTables card: the force tables of the NonlinearBushingLoad3D nonlinear loads between two grid
// points, as a matrix of tables over the rotor speed (SOL 400 rotor dynamics).
//
// Record: NonlinearBushingForceTables;id;form;minimumFreq;maximumFreq;termTable11;termTable12;termTable13;
//     termTable14;termTable15;termTable16;termTable21;termTable22;termTable23;termTable24;termTable25;termTable26;
//     termTable31;termTable32;termTable33;termTable34;termTable35;termTable36;termTable41;termTable42;termTable43;
//     termTable44;termTable45;termTable46;termTable51;termTable52;termTable53;termTable54;termTable55;termTable56;
//     termTable61;termTable62;termTable63;termTable64;termTable65;termTable66
// id is the number of the force group that a NonlinearBushingLoad3D names (the loadId1 and loadId2 of the load),
// required. form is SymmetricForm when blank. minimumFreq and maximumFreq are the lowest and highest rotor speed for
// which the tables are valid; maximumFreq is required and above 0.0, minimumFreq has no default on the format and is
// 0.0 when blank. Every Pij is the ID of a TableDynamicTwoVariables (the format: the table that gives the TableDynamic
// of the force against the displacement or velocity, for each rotor speed): a table in the space of the dynamic tables.
// A term that the form has and that is left blank is kept as blank (0: no table, the term is a zero force), though the
// format calls the terms of the form "needed"; a term that the form has no cell for (an upper triangle term of a
// SymmetricForm card, an off-diagonal term of a DiagonalForm card) is refused. The layout is the one of the three forms
// of the format.
//
// The card is the group that a NonlinearBushingLoad3D names by id, and has an ID space of its own (one card per id).
struct NonlinearBushingForceTablesCard
{
    using Terms = std::array<std::array<base::EntityId, BUSHING_MATRIX_SIZE>, BUSHING_MATRIX_SIZE>;

    base::EntityId id = 0;
    BushingForm form = BushingForm::Symmetric;
    double minimumFreq = 0.0;
    double maximumFreq = 0.0;
    Terms tables =
        {}; // tables[i][j] is the TableDynamicTwoVariables of the term P(i+1)(j+1); 0 where blank or not in the form
};

} // namespace oor::model
