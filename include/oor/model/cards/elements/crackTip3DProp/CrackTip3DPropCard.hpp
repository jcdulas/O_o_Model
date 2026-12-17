#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One CrackTip3DProp card: the property of a CrackTip3D crack tip element.
//
// Record: CrackTip3DProp;id;matId;gammaCoefficient;phiAngle
//
// matId is an IsoMat or an AnisoMat3D. gammaCoefficient is the exponent of the displacement field (0.5 by default) and
// phiAngle the angle in degrees, from the element x axis, along which the stress intensity factors are found (180.0 by
// default); the format says other values than the defaults of these two have not been tested.
struct CrackTip3DPropCard
{
    static constexpr double DEFAULT_GAMMA = 0.5;
    static constexpr double DEFAULT_PHI = 180.0;

    base::EntityId id = 0;
    base::EntityId matId = 0;
    double gammaCoefficient = DEFAULT_GAMMA;
    double phiAngle = DEFAULT_PHI;
};

} // namespace oor::model
