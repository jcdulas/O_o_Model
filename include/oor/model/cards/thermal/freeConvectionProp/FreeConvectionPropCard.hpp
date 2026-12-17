#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <optional>

namespace oor::model
{

// One FreeConvectionProp card: the free convection property of the surface elements a FreeConvection names.
//
// Record:
//   FreeConvectionProp;id;matId;matrixForm;convectionExponent;formulaKind;convectionCoefficient1;
//     convectionCoefficient2;convectionCoefficient3;convectionCoefficient4;convectionCoefficient5;
//     convectionCoefficient6;convectionCoefficient7;convectionCoefficient8
//   FreeConvectionProp;id;matId;matrixForm;convectionExponent;formulaKind;tableId;characteristicLength;inletNode;
//     directionFrameId;direction1;direction2;direction3
// Alternate layout, formulaKind 3: the coefficient is given for each of up to eight ambient points
// (convectionCoefficient1 to convectionCoefficient8).
// A card has one layout or the other, told by formulaKind (field 5). matrixForm is 0 (blank), 1, 10, 11, 20 or 21 and
// convectionExponent is 0.0 when blank. matId is a HeatIsoMat (the coefficient for formulaKind 0, the conductivity for
// formulaKind 2); it may be blank for formulaKind 1 and 3. tableId is a TableHeatTwoVariables of the two-variable
// function of formulaKind 1 and 2. A blank convectionCoefficient2 to convectionCoefficient8 is convectionCoefficient1
// (format
//    reference): stored resolved and always written; `h` is all zeros for the other FTYPEs.
struct FreeConvectionPropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0; // 0: blank
    int matrixForm = 0;
    double convectionExponent = 0.0;
    int formulaKind = 0;
    base::EntityId tableId = 0; // 0: blank
    std::optional<double> characteristicLength;
    base::EntityId inletNode = 0; // 0: blank
    base::EntityId directionFrameId = 0;
    std::optional<double> direction1;
    std::optional<double> direction2;
    std::optional<double> direction3;
    std::array<double, 8> convectionCoefficient = {};
};

} // namespace oor::model
