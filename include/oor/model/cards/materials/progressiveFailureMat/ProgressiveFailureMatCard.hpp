#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

// One keyword line of a ProgressiveFailureMat card: the keyword and its values, a blank value being absent. The values
// are, by keyword:
//   NodeTemperatureLoad     AF AC AT referenceTemperature                     the thermal expansion coefficients and
//     the reference
//   temperature unidirectional   M MU-FC MU-TF MU-CT               the exponent of the fracture mode and the friction
//   coefficients woven    M MU-WF MU-WT MU-FT               (the same for a woven material) fibreDirection,
//     crossDirection, thicknessDirection, warpDirection
//   a material direction: nine values, the five of its tension line (E, R, strain at break, reduction ratio, Poisson's
//                                              ratio) and the four of its compression line (E, R, strain at break,
//                                              reduction ratio)
//   fibreCrossShear, crossThicknessShear, TransferFunction-DIR, warpFibreShear, fibreThicknessShear, thicknessWarpShear
//     a shear plane: six values (node, R, shear strain,
//   residual node, residual shear strain, reduction ratio)
struct ProgressiveFailureMatEntry
{
    std::string keyword;
    std::vector<std::optional<double>> values;
};

// One ProgressiveFailureMat card: the progressive failure properties of an orthotropic material by the Cuntze-Bold
// material model (2D and 3D).
//
// Record: ProgressiveFailureMat;id;failure;density;<keyed sections>
//   Temperature;entryValue1;entryValue2;entryValue3;entryValue4
//   Unidirectional;entryValue1;entryValue2;entryValue3;entryValue4
//   WovenFabric;entryValue1;entryValue2;entryValue3;entryValue4
//   FiberDirection;entryValue1;entryValue2;entryValue3;entryValue4;entryValue5;entryValue6;entryValue7;entryValue8;
//     entryValue9
//   CrossDirection;entryValue1;entryValue2;entryValue3;entryValue4;entryValue5;entryValue6;entryValue7;entryValue8;
//     entryValue9
//   ThicknessDirection;entryValue1;entryValue2;entryValue3;entryValue4;entryValue5;entryValue6;entryValue7;
//     entryValue8;entryValue9
//   WarpDirection;entryValue1;entryValue2;entryValue3;entryValue4;entryValue5;entryValue6;entryValue7;entryValue8;
//     entryValue9
//   FiberCrossShear;entryValue1;entryValue2;entryValue3;entryValue4;entryValue5;entryValue6
//   CrossThicknessShear;entryValue1;entryValue2;entryValue3;entryValue4;entryValue5;entryValue6
//   ThicknessFiberShear;entryValue1;entryValue2;entryValue3;entryValue4;entryValue5;entryValue6
//   WarpFiberShear;entryValue1;entryValue2;entryValue3;entryValue4;entryValue5;entryValue6
//   FiberThicknessShear;entryValue1;entryValue2;entryValue3;entryValue4;entryValue5;entryValue6
//   ThicknessWarpShear;entryValue1;entryValue2;entryValue3;entryValue4;entryValue5;entryValue6
// The keywords fibreDirection and thicknessDirection name the fibre and thickness directions of a unidirectional
// material and the fill and thickness directions of a woven one, so the entries are kept in the order of the card; the
// card is written in that order. The format is not consistent about where the exponent M sits on the unidirectional and
// WovenFabric lines (first or last), so the card checks none of their values. The compression line of a direction is
// written when it has a value. failure is CuntzeBold, the default and the only theory the format
//  names; density is 0.0 when blank. The material ID is in the space every material type shares.
struct ProgressiveFailureMatCard
{
    static constexpr const char* DEFAULT_FAILURE = "CuntzeBold";

    base::EntityId id = 0;
    std::string failure = DEFAULT_FAILURE;
    double density = 0.0;
    std::vector<ProgressiveFailureMatEntry> entries;
};

} // namespace oor::model
