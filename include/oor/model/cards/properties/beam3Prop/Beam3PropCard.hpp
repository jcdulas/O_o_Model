#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One cross-section of a Beam3Prop: end A, end B or the middle node C.
struct Beam3PropStation
{
    double area = 0.0;
    double bendingInertiaZ = 0.0; // area moments of inertia about the local z and y axes, and the product of inertia
    double bendingInertiaY = 0.0;
    double productInertiaYZ = 0.0;
    double torsionConstant = 0.0;            // torsional stiffness parameter
    double nonStructMass = 0.0;              // nonstructural mass per unit length
    std::array<double, 8> stressPoints =
        {}; // the local (y, z) of the stress points: stressPointCy stressPointCz stressPointDy stressPointDz
            // stressPointEy stressPointEz stressPointFy stressPointFz
    std::array<double, 2> neutralAxis = {}; // neutralAxisY neutralAxisZ: the neutral axis
    std::array<double, 2> nsmCenter = {};   // nsmCenterY nsmCenterZ: the center of gravity of the nonstructural mass
    std::array<double, 3> nsmInertia =
        {}; // nsmInertiaY nsmInertiaZ nsmInertiaYZ: the nonstructural mass moments of inertia per length
    double warpingCoefficient = 0.0;
    // The warping function at the stress points and its gradients, point after point: warpingAtC warpingGradientYAtC
    // warpingGradientZAtC  warpingAtD warpingGradientYAtD warpingGradientZAtD  warpingAtE warpingGradientYAtE
    // warpingGradientZAtE  warpingAtF warpingGradientYAtF warpingGradientZAtF
    std::array<double, 12> warping = {};
    // stressOutput of ends B and C: Yes (the stress points of the card) when true, YesSameAsEndA (the points of end A,
    // the default) when false. End A has no stressOutput field and holds false.
    bool stressOutput = false;
};

// One Beam3Prop card: the property of a three-node beam element (Beam3).
//
// Record: Beam3Prop;id;matId;area;bendingInertiaZ;bendingInertiaY;productInertiaYZ;torsionConstant;nonStructMass;
//     stressPointCy;stressPointCz;stressPointDy;stressPointDz;stressPointEy;stressPointEz;stressPointFy;
//     stressPointFz;stressOutputEndB;areaEndB;bendingInertiaZEndB;bendingInertiaYEndB;productInertiaYZEndB;
//     torsionConstantEndB;nonStructMassEndB;stressPointCyEndB;stressPointCzEndB;stressPointDyEndB;stressPointDzEndB;
//     stressPointEyEndB;stressPointEzEndB;stressPointFyEndB;stressPointFzEndB;stressOutputNodeC;areaNodeC;
//     bendingInertiaZNodeC;bendingInertiaYNodeC;productInertiaYZNodeC;torsionConstantNodeC;nonStructMassNodeC;
//     stressPointCyNodeC;stressPointCzNodeC;stressPointDyNodeC;stressPointDzNodeC;stressPointEyNodeC;
//     stressPointEzNodeC;stressPointFyNodeC;stressPointFzNodeC;shearFactorY;shearFactorZ;neutralAxisY;neutralAxisZ;
//     neutralAxisYEndB;neutralAxisZEndB;neutralAxisYNodeC;neutralAxisZNodeC;nsmCenterY;nsmCenterZ;nsmCenterYEndB;
//     nsmCenterZEndB;nsmCenterYNodeC;nsmCenterZNodeC;nsmInertiaY;nsmInertiaZ;nsmInertiaYZ;nsmInertiaYEndB;
//     nsmInertiaZEndB;nsmInertiaYZEndB;nsmInertiaYNodeC;nsmInertiaZNodeC;nsmInertiaYZNodeC;warpingCoefficient;
//     warpingCoefficientEndB;warpingCoefficientNodeC;stressLocation;warpingAtC;warpingGradientYAtC;
//     warpingGradientZAtC;warpingAtD;warpingGradientYAtD;warpingGradientZAtD;warpingAtE;warpingGradientYAtE;
//     warpingGradientZAtE;warpingAtF;warpingGradientYAtF;warpingGradientZAtF;warpingAtCEndB;warpingGradientYAtCEndB;
//     warpingGradientZAtCEndB;warpingAtDEndB;warpingGradientYAtDEndB;warpingGradientZAtDEndB;warpingAtEEndB;
//     warpingGradientYAtEEndB;warpingGradientZAtEEndB;warpingAtFEndB;warpingGradientYAtFEndB;warpingGradientZAtFEndB;
//     warpingAtCNodeC;warpingGradientYAtCNodeC;warpingGradientZAtCNodeC;warpingAtDNodeC;warpingGradientYAtDNodeC;
//     warpingGradientZAtDNodeC;warpingAtENodeC;warpingGradientYAtENodeC;warpingGradientZAtENodeC;warpingAtFNodeC;
//     warpingGradientYAtFNodeC;warpingGradientZAtFNodeC
//
// Blank values are stored resolved (as the field descriptions say): productInertiaYZ(A) is 0.0, torsionConstant(A) is
// bendingInertiaZ(A) + bendingInertiaY(A), and every value of B and C that is blank takes the value of end A, except
// the stress points (0.0).
struct Beam3PropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    std::array<Beam3PropStation, 3> stations; // end A, end B, node C
    double shearFactorY = 1.0;                // shear effectiveness factors in the local y and z directions
    double shearFactorZ = 1.0;
    bool gaussStress =
        false; // stressLocation = GaussPoints (output at the Gauss points) or Node (at A, B and C, the default)
    // when every warping field of the card is blank, the stresses and strains of the warping are not
    // recovered. A zero given is not a blank, so the card keeps whether any warping field was given (the warping
    // values of every station are then written, and they are all zero when it is false).
    bool warpingGiven = false;
};

} // namespace oor::model
