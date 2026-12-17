#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One point of a TableScattered3D: three coordinates and the value of the function there.
struct TableScattered3DPoint
{
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double value = 0.0; // the value of the function at the point

    [[nodiscard]] bool operator==(const TableScattered3DPoint&) const noexcept = default;
};

// One TableScattered3D card: a function of three variables given by scattered points, which only the GeneralFrame (a
// general coordinate system whose angles are tables, matrixForm = Table) uses. It is not one of the TableOneVariable,
// TableMultiVariableOrdered or TableMultiVariableByPoint forms of SOL 400, but the SOL 400 tables and this card share
// the category MultiDimensionalTable, because a GeneralFrame names the one and the others name the rest by the same
// kind of number.
//
// Record: TableScattered3D;id;xOffset;yOffset;zOffset;valueOffset;<points: pointX;pointY;pointZ;pointValue>
// A point takes four fields, so the points follow each other without a gap and tableEnd is the field after the last
// pointValue (the first field of a line when the last point ends a line). xOffset, yOffset, zOffset and valueOffset are
// an offset of the three variables and of the function (0.0 when blank), and so is every coordinate and value of a
// point, so that a blank field inside a point is 0.0 too and a point of blank fields is a point at the origin. The
// format asks for two continuation entries at least; as the points are packed (two to a line, tableEnd right after the
// last), that means at least two points.
//
// The value of the function at a point of space is a mean of the values of the four points nearest to it, weighted by
// the inverse of their distance, with the offsets applied. The card keeps the points and evaluates
// nothing. The id is unique among the cards of the four multi-dimensional tables (IdSpace::PerCardType).
struct TableScattered3DCard
{
    base::EntityId id = 0;
    double xOffset = 0.0;
    double yOffset = 0.0;
    double zOffset = 0.0;
    double valueOffset = 0.0;
    std::vector<TableScattered3DPoint> points;
};

} // namespace oor::model
