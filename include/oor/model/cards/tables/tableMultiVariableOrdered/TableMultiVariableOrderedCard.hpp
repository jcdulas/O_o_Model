#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/tables/TableClosureSupport.hpp"

#include <cstddef>
#include <vector>

namespace oor::model
{

// One independent variable of a TableMultiVariableOrdered: what it is, how the table behaves past its data, and the
// values it takes.
struct TableMultiVariableOrderedVariable
{
    int kind = 0; // kind<i>, greater than zero
    int extrapolation = TABLE_DEFAULT_EXTRAPOLATION;
    base::EntityId belowRangeTableId =
        0; // belowRangeTableId<i> and aboveRangeTableId<i>: not used by the program, kept as written
    base::EntityId aboveRangeTableId = 0;
    int smoothing = 0;
    std::vector<double> x; // the valueCount<i> values of the variable (valueCount<i> is the number of values)
};

// One TableMultiVariableOrdered card (SOL 400): the second form of the table of several variables entry, a quantity
// that is a function of one to four variables (strain, temperature, strain rate, ...) whose values are on a grid. The
// data are entered one row at a time: the values of each variable, then the values of the function on the grid they
// make.
//
// Record: TableMultiVariableOrdered;id;variableCount;kind1;kind2;kind3;kind4;valueCount1;valueCount2;valueCount3;
//     valueCount4;extrapolation1;extrapolation2;extrapolation3;extrapolation4;belowRangeTableId1;aboveRangeTableId1;
//     belowRangeTableId2;aboveRangeTableId2;belowRangeTableId3;aboveRangeTableId3;belowRangeTableId4;
//     aboveRangeTableId4;smoothing1;smoothing2;smoothing3;smoothing4;<xValues1: variableValues1>;
//     <xValues2: variableValues2>;<xValues3: variableValues3>;<xValues4: variableValues4>;<yValues: ordinate>
// Each list of variableValues values starts on a line of its own (field 33 for the first, then the next line boundary),
// and so do the ordinate values: the card has blank fields between the end of a list and the next line, and no other
// field after its last value. The format gives no tableEnd. Eight values to a line.
//
// The card is a function of the first variableCount variables, every one of them with valueCount<i> greater than zero:
// `variables` holds the variableCount of them (1 to 4) and the number of values of each is the size of its `x`. The
// fields of a variable beyond variableCount (kind, valueCount, extrapolation, belowRangeTableId, aboveRangeTableId,
// smoothing) are blank; extrapolation and smoothing may hold their defaults, 2 and 0, there, which means the same
// thing. The ordinate values are one per point of the grid, so there are valueCount1 x valueCount2 x ... of them. The
// format does not draw the order in which a row of the grid follows the others and the card does not evaluate the
// table: `y` keeps the order of the card. kind, extrapolation, smoothing, belowRangeTableId and aboveRangeTableId have
// the meaning they have in a TableOneVariable (see its card).
//
// The id is unique among the cards of the four multi-dimensional tables (IdSpace::PerCardType).
struct TableMultiVariableOrderedCard
{
    static constexpr std::size_t MAX_VARIABLES = 4;

    base::EntityId id = 0;
    std::vector<TableMultiVariableOrderedVariable> variables; // variableCount = size(), 1 to 4
    std::vector<double> ordinate;
};

} // namespace oor::model
