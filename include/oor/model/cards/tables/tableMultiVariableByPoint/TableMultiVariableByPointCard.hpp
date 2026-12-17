#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/tables/TableClosureSupport.hpp"

#include <cstddef>
#include <vector>

namespace oor::model
{

// One independent variable of a TableMultiVariableByPoint: what it is, how the table behaves past its data, and the
// values it takes.
struct TableMultiVariableByPointVariable
{
    int kind = 0; // kind<i>, greater than zero
    int extrapolation = TABLE_DEFAULT_EXTRAPOLATION;
    base::EntityId belowRangeTableId =
        0; // belowRangeTableId<i> and aboveRangeTableId<i>: not used by the program, kept as written
    base::EntityId aboveRangeTableId = 0;
    int smoothing = 0;
    std::vector<double> x; // the valueCount<i> values of the variable (valueCount<i> is the number of values)
};

// One TableMultiVariableByPoint card (SOL 400): the third form of the table of several variables entry, a quantity that
// is a function of one to four variables (strain, temperature, strain rate, ...) whose values are on a grid. The format
// says this form takes its data one point at a time (the TableMultiVariableOrdered takes them one row at a time), but
// Record: TableMultiVariableByPoint;id;variableCount;kind1;kind2;kind3;kind4;valueCount1;valueCount2;valueCount3;
//     valueCount4;extrapolation1;extrapolation2;extrapolation3;extrapolation4;belowRangeTableId1;aboveRangeTableId1;
//     belowRangeTableId2;aboveRangeTableId2;belowRangeTableId3;aboveRangeTableId3;belowRangeTableId4;
//     aboveRangeTableId4;smoothing1;smoothing2;smoothing3;smoothing4;<xValues1: variableValues1>;
//     <xValues2: variableValues2>;<xValues3: variableValues3>;<xValues4: variableValues4>;<yValues: ordinate>
// function. This card reads that layout, and, as the TableMultiVariableOrdered, wants one ordinate value for each point
// of the grid the variableValues lists make; a deck that has another count is refused (and, in a tolerant model, kept
// as text) rather than guessed.
//
// Each list of variableValues values starts on a line of its own (field 33 for the first, then the next line boundary),
// and so do the ordinate values: the card has blank fields between the end of a list and the next line, and no other
// field after its last value. The format gives no tableEnd. Eight values to a line.
//
// The card is a function of the first variableCount variables, every one of them with valueCount<i> greater than zero:
// `variables` holds the variableCount of them (1 to 4) and the number of values of each is the size of its `x`. The
// fields of a variable beyond variableCount (kind, valueCount, extrapolation, belowRangeTableId, aboveRangeTableId,
// smoothing) are blank; extrapolation and smoothing may hold their defaults, 2 and 0, there, which means the same
// thing. The ordinate values are one per point of the grid, so there are valueCount1 x valueCount2 x ... of them, in
// the order of the card (the format does not say in which order the grid is walked, and the card does not evaluate the
// table). kind, extrapolation, smoothing, belowRangeTableId and aboveRangeTableId have the meaning they have in a
// TableOneVariable (see its card).
//
// The id is unique among the cards of the four multi-dimensional tables (IdSpace::PerCardType).
struct TableMultiVariableByPointCard
{
    static constexpr std::size_t MAX_VARIABLES = 4;

    base::EntityId id = 0;
    std::vector<TableMultiVariableByPointVariable> variables; // variableCount = size(), 1 to 4
    std::vector<double> ordinate;
};

} // namespace oor::model
