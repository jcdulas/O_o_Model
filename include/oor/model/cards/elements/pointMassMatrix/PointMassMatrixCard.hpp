#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One PointMassMatrix card: a concentrated mass at a grid point, given as a full 6 x 6 symmetric mass matrix.
//
// Record: PointMassMatrix;id;node;frameId;massTerm11;massTerm21;massTerm22;massTerm31;massTerm32;massTerm33;
//     massTerm41;massTerm42;massTerm43;massTerm44;massTerm51;massTerm52;massTerm53;massTerm54;massTerm55;massTerm61;
//     massTerm62;massTerm63;massTerm64;massTerm65;massTerm66
//
// The matrix is kept the way the card gives it: the 21 values of the lower triangle, row by row (massTerm11,
// massTerm21, massTerm22, massTerm31, massTerm32, massTerm33, ..., massTerm61 to massTerm66). A blank value is 0.
// frameId is the coordinate system of the matrix: 0 (or blank) is the basic one.
struct PointMassMatrixCard
{
    static constexpr std::size_t VALUE_COUNT = 21;

    base::EntityId id = 0;
    base::EntityId node = 0;
    base::EntityId frameId = 0;
    std::array<double, VALUE_COUNT> massMatrix = {};

    // The position in `m` of the term of row `row` and column `column` (1 to 6, column <= row): M(row)(column).
    [[nodiscard]] static constexpr std::size_t indexOf(std::size_t row, std::size_t column) noexcept
    {
        return row * (row - 1) / 2 + (column - 1);
    }
};

} // namespace oor::model
