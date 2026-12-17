#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One GapProp card: the property of a gap element (Gap2).
//
// Record: GapProp;id;initialOpening;preload;closedStiffness;openStiffness;transverseStiffness;frictionCoeff1;
//     frictionCoeff2;maxPenetration;maxAdjustmentRatio;minPenetrationRatio
//
// openStiffness, transverseStiffness and frictionCoeff2 have defaults that depend on other fields (1.0E-14
// closedStiffness, frictionCoeff1 closedStiffness and frictionCoeff1), so they are stored resolved and always written.
// A blank closedStiffness is 1.0E8 (the format names no default for it).
struct GapPropCard
{
    static constexpr double DEFAULT_CLOSED_STIFFNESS = 1.0e8;
    static constexpr double DEFAULT_MAX_ADJUSTMENT_RATIO = 100.0;
    static constexpr double DEFAULT_MIN_PENETRATION_RATIO = 0.001;

    base::EntityId id = 0;
    double initialOpening = 0.0;                       // initial gap opening
    double preload = 0.0;                              // preload
    double closedStiffness = DEFAULT_CLOSED_STIFFNESS; // axial stiffness of the closed gap
    double openStiffness = 0.0;                        // axial stiffness of the open gap
    double transverseStiffness = 0.0;                  // transverse stiffness of the closed gap
    double frictionCoeff1 = 0.0; // coefficient of static friction (adaptive gap) or of friction in the y direction
    double frictionCoeff2 = 0.0; // coefficient of kinetic friction (adaptive gap) or of friction in the z direction
    double maxPenetration = 0.0; // maximum allowable penetration; a positive value activates the penalty adjustment
    // maximum allowable adjustment ratio of the penalty values
    double maxAdjustmentRatio = DEFAULT_MAX_ADJUSTMENT_RATIO;
    // fraction of maxPenetration that is the lower bound of the allowable penetration
    double minPenetrationRatio = DEFAULT_MIN_PENETRATION_RATIO;
};

} // namespace oor::model
