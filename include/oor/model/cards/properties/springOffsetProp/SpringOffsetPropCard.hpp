#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// One SpringOffsetProp card (SOL 700): the property of a translational spring element SpringOffsetExplicit, linear or
// nonlinear.
//
// Record: SpringOffsetProp;id;stiffness;tensileFailureForce;compressiveFailureForce;loadingTableId;unloadingTableId
// The values of the line 3 are in fields 17 to 21, not 9 to 13: the second line has every cell empty, so a deck that
// leaves it out puts stiffness in the wrong field and is refused (a stiffness in field 9 is an error, not a guess). id
// is a property number, unique among the properties (the card is a primary property): the SpringOffsetExplicit names
// it.
//
// The card is linear or nonlinear, never both: linear:    stiffness is required (a real above 0.0, the stiffness: force
//   per displacement). tensileFailureForce and compressiveFailureForce, the
//              tensile and compressive failure forces (above 0.0), are optional and have no default (a blank one
//              means that the spring does not fail), so they are std::optional. loadingTableId and unloadingTableId are
//                not allowed.
//   nonlinear: loadingTableId is required, the TableDynamic of the force against the displacement while loading.
//     unloadingTableId is
//   optional, the table of the unloading path (the format says a table: the card treats it as a TableDynamic like
//              loadingTableId, since every force-deflection curve of SOL 700 is one; a TableMaterial or another kind
//              named there is reported as an unresolved reference); blank, the unloading path is the loading path.
//              stiffness, tensileFailureForce and compressiveFailureForce are not allowed.
// The format asks the two curves to be consistent (both with negative and positive values, or both with positive values
// only): that depends on the tables, which the card does not look at.
struct SpringOffsetPropCard
{
    base::EntityId id = 0;
    std::optional<double> stiffness;               // set: the linear form
    std::optional<double> tensileFailureForce;     // linear form only
    std::optional<double> compressiveFailureForce; // linear form only
    base::EntityId loadingTableId = 0;             // the TableDynamic of the nonlinear form (0 for the linear form)
    base::EntityId unloadingTableId = 0;           // the table of the unloading path (0: the same as loadingTableId)

    [[nodiscard]] bool isLinear() const noexcept { return stiffness.has_value(); }
};

} // namespace oor::model
