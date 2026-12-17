#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace oor::model
{

// kind of a RigidBodySearched: how the two grid points of the RigidBodyStar it generates are chosen. A blank kind
// (std::nullopt in the card) searches the whole model, which is the format default. The enumerators are
// numbered in the order of RIGID_BODY_SEARCHED_TYPE_WORDS.
enum class RigidBodySearchedType : std::uint8_t
{
    Nmflip,  // Swapped: the independent and the dependent grid are exchanged after the search
    Iirbe2,  // ClosestRigidBodyStars: the grids are the independent grids of the two closest existing RigidBodyStar
             // elements
    Nmiirbe2 // ClosestRigidBodyStarsSwapped: ClosestRigidBodyStars with the independent and the dependent grid
             // exchanged
};

inline constexpr std::array<std::string_view, 3> RIGID_BODY_SEARCHED_TYPE_WORDS{"Swapped", "ClosestRigidBodyStars",
                                                                                "ClosestRigidBodyStarsSwapped"};

// One RigidBodySearched card: a RigidBodyStar that the solver builds itself. It searches the model for the two grid
// points closest to a search location (a GeomPoint or a Node named by spotNode, or the coordinates xStation, yStation,
// zStation); the closest becomes the independent grid independentNode and the next one the dependent grid dependentNode
// of a RigidBodyStar that has the ID of the card. The card names no grid point of the rigid body: the library has no
// connectivity for it, only the search point.
//
// Record: RigidBodySearched;id;spotNode;kind;referenceTemperature;radius;dependentComponents;alphaCoefficient;
//     xStation;yStation;zStation;<independentList: independentNodes>;<dependentList: dependentNodes>
// Field 4 (the blank cell after kind) is not used. The second line starts the search point in its first three fields;
// the lists start in the fourth and go on over the continuation lines. The format draws the same card in several ways
// (the lists written in other places of the lines, a list that starts at the first field of the line, no search point
// when spotNode is given): they are all this layout, because the lists have no fixed position, only an order and an
// listEndMarker.
//
// independentNodes lists the grids that may not be independentNode, dependentNodes the grids that may not be
// dependentNode (the exclusion lists), each as single IDs and "a through b" ranges that need not all exist. An
// independentNodes list must be closed by the word listEndMarker, and a dependentNodes list comes after that
// listEndMarker, so a card with a dependentNodes list and no independentNodes list starts its lists with listEndMarker.
// The card keeps the two lists as written (runs) and writes the listEndMarker whenever one of them is not empty; a card
// with neither list has no listEndMarker.
//
// radius is the search radius. The format takes it positive or negative (a negative radius makes the two grids
// coincident with the search location), so zero is refused and a blank radius is an error. dependentComponents, the
// dependent components of dependentNode, is 123456 when blank. referenceTemperature and alphaCoefficient are the
// thermal reference temperature and expansion coefficient, 0.0 when blank (the format gives the default 0.0 for
// referenceTemperature and a real or blank for alphaCoefficient; the RigidBodyStar card stores both as 0.0 and so does
// this one).
//
// spotNode and the coordinates are two ways to say where to search, so exactly one of them is given. The coordinates
// count as given when at least one of xStation, yStation and zStation is not blank (a blank one is 0.0 when the point
// is used); each is kept as written, so a blank is not a zero.
struct RigidBodySearchedCard
{
    static constexpr std::int32_t DEFAULT_COMPONENTS = 123456;

    base::EntityId id = 0;       // an element ID: the space of all the elements
    base::EntityId spotNode =
        0; // a GeomPoint or Node; 0 when blank (the search location is xStation, yStation, zStation)
    std::optional<RigidBodySearchedType> type;
    double referenceTemperature = 0.0;
    double radius = 0.0;
    std::int32_t dependentComponents = DEFAULT_COMPONENTS; // the digits of the dependent components, ascending
    double alphaCoefficient = 0.0;
    std::optional<double> xStation;
    std::optional<double> yStation;
    std::optional<double> zStation;
    std::vector<IdRun> independentNodes; // the grids that may not be the independent grid
    std::vector<IdRun> dependentNodes;   // the grids that may not be the dependent grid
};

} // namespace oor::model
