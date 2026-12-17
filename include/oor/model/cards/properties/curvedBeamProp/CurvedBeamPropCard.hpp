#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <limits>

namespace oor::model
{

// The two layouts of a CurvedBeamProp.
enum class CurvedBeamPropForm : std::uint8_t
{
    Section, // the cross-section is given by its area, moments of inertia and torsional stiffness
    Pipe     // the alternate format for elbows and curved pipes: mean radius and wall thickness
};

// One CurvedBeamProp card: the property of a curved beam, curved pipe or elbow (CurvedBeam2).
//
// Record:
//   CurvedBeamProp;id;matId;flexibilityOption;meanRadius;thickness;internalPressure;bendRadius;arcAngle;
//     nonStructMass;centroidRadialOffset;centerZ
//   CurvedBeamProp;id;matId;area;bendingInertia1;bendingInertia2;torsionConstant;bendRadius;arcAngle;stressPointCy;
//     stressPointCz;stressPointDy;stressPointDz;stressPointEy;stressPointEz;stressPointFy;stressPointFz;shearFactor1;
//     shearFactor2;nonStructMass;centroidRadialOffset;centerZ;neutralAxisOffset
//
// Only the members of the form of the card are used; the others stay at their values below (zero, NaN for a blank
// field) and `check` refuses anything else. bendRadius, arcAngle, internalPressure and neutralAxisOffset can be blank:
// bendRadius and arcAngle are then given by the CurvedBeam2 (they are NaN here), a blank neutralAxisOffset is the
// neutral axis offset the format formula gives, a blank internalPressure is no internal pressure. shearFactor1 and
// shearFactor2 are 0.0 when blank.
struct CurvedBeamPropCard
{
    static constexpr double NOT_GIVEN = std::numeric_limits<double>::quiet_NaN();

    base::EntityId id = 0;
    base::EntityId matId = 0;
    CurvedBeamPropForm form = CurvedBeamPropForm::Section;

    // Section form.
    double area = 0.0;            // area
    double bendingInertia1 = 0.0; // area moments of inertia in planes 1 and 2
    double bendingInertia2 = 0.0;
    double torsionConstant = 0.0; // torsional stiffness
    // (r, z) of the stress recovery points C, D, E, F: stressPointCy stressPointCz stressPointDy stressPointDz
    // stressPointEy stressPointEz stressPointFy stressPointFz
    std::array<double, 8> stressPoints = {};
    double shearFactor1 = 0.0; // shear stiffness factors in planes 1 and 2
    double shearFactor2 = 0.0;
    double neutralAxisOffset = NOT_GIVEN; // radial offset of the neutral axis from the geometric centroid

    // Pipe form.
    int flexibilityOption = 0;           // flexibility and stress intensification factors, 1 to 3
    double meanRadius = 0.0;             // mean cross-sectional radius
    double thickness = 0.0;              // wall thickness
    double internalPressure = NOT_GIVEN; // internal pressure

    // Both forms.
    double bendRadius = NOT_GIVEN;     // bend radius of the line of centroids
    double arcAngle = NOT_GIVEN;       // arc angle of the element, in degrees
    double nonStructMass = 0.0;        // nonstructural mass per unit length
    double centroidRadialOffset = 0.0; // radial offset of the geometric centroid from nodeA and nodeB
    double centerZ =
        0.0; // offset of the geometric centroid perpendicular to the plane of nodeA, nodeB and the vector v
};

} // namespace oor::model
