#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One ForcedConvectionProp card: the forced convection property of the surface elements a ForcedConvection names.
//
// Record: ForcedConvectionProp;id;matId;matrixForm;massFlowConvection;coefficient;reynoldsExponent;
//     prandtlExponentInner;prandtlExponentOuter
// matId is the HeatIsoMat of the working fluid (its conductivity, heat capacity and viscosity). matrixForm is 0
// (blank), 1, 10, 11, 20 or 21, massFlowConvection is 0 (blank) or 1, coefficient is required, reynoldsExponent,
// prandtlExponentInner and prandtlExponentOuter are 0.0 when blank.
struct ForcedConvectionPropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    int matrixForm = 0;
    int massFlowConvection = 0;
    double coefficient = 0.0;
    double reynoldsExponent = 0.0;
    double prandtlExponentInner = 0.0;
    double prandtlExponentOuter = 0.0;
};

} // namespace oor::model
