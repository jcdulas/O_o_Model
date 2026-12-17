#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AcousticAbsorberProp card: the property of an AcousticAbsorber frequency-dependent acoustic absorber element.
//
// Record: AcousticAbsorberProp;id;resistanceTableId;reactanceTableId;impedanceScale;area;damping;stiffness;
//     characteristicImpedance
// resistanceTableId and reactanceTableId are the TableDynamic of the resistance and the reactance as functions of
// frequency (0 when blank). impedanceScale, area and characteristicImpedance are 1.0 when blank, damping and stiffness
// 0.0; at least one of resistanceTableId, reactanceTableId, damping and stiffness must be given.
struct AcousticAbsorberPropCard
{
    base::EntityId id = 0;
    base::EntityId resistanceTableId = 0;
    base::EntityId reactanceTableId = 0;
    double impedanceScale = 1.0;
    double area = 1.0;
    double damping = 0.0;
    double stiffness = 0.0;
    double characteristicImpedance = 1.0;
};

} // namespace oor::model
