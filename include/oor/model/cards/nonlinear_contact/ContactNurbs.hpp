#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactSections.hpp"
#include "oor/model/core/CardProblem.hpp"
#include "oor/model/format/FieldReader.hpp"
#include "oor/model/format/FieldWriter.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

// The control data of a NurbsSurface curve or surface of a rigid contact body, as ContactNurbsCurve,
// ContactNurbsSurface, ContactTrimCurve and the NurbsSurface forms of ContactBody lay it out: keyword lists on lines of
// their own. One kind of value used inside one family.
//
//   Node  G1 G2 G3 ...        the grid points of the control points      (or)
//   coordinates position1 Y1 [Z1] position2 ...   the coordinates of the control points, with no grid points
//   homogeneous  Homo1 Homo2 ...     the homogeneous coordinates (0.0 to 1.0), one for each control point
//   knots  Knot1 Knot2 ...     the knot vector(s) (0.0 to 1.0)
// The list of values after a keyword goes on over the next lines (seven to a line, the first field of those lines
// blank).
struct ContactNurbsData
{
    bool byCoordinates = false;        // coordinates in place of Node
    std::vector<base::EntityId> grids; // Node
    std::vector<double> coordinates;   // coordinates
    std::vector<double> homogeneous;   // homogeneous
    std::vector<double> knots;         // knots

    [[nodiscard]] bool operator==(const ContactNurbsData&) const = default;
};

// The keywords of the lists, for the section splitter of the card: Nodes, coordinates, homogeneous and knots.
inline constexpr std::string_view NURBS_GRID = "Node";
inline constexpr std::string_view NURBS_COORD = "Coordinates";
inline constexpr std::string_view NURBS_HOMO = "HomogeneousCoordinates";
inline constexpr std::string_view NURBS_KNOT = "KnotVector";

// Reads the Node or coordinates, homogeneous and knots sections of a card that were found by splitContactSections. A
// list may not be given twice, Node and coordinates cannot coexist.
[[nodiscard]] ContactNurbsData readContactNurbsData(FieldReader& reader, const std::vector<ContactSection>& sections);

// Writes the lists, each on lines of its own, from the line that starts at field `lineStart`; returns the first field
// of the next free line. A list that is empty is not written.
int writeContactNurbsData(FieldWriter& writer, int lineStart, const ContactNurbsData& data);

// The first problem of the data, given how many control points the card says (`points`), how many values each has when
// it is given by coordinates (`coordinatesPerPoint`: 2 or 3) and how many knots. `name` of the card is in the messages.
[[nodiscard]] std::optional<CardProblem> checkContactNurbsData(const ContactNurbsData& data, std::int64_t points,
                                                               int coordinatesPerPoint, std::int64_t knots);

} // namespace oor::model
