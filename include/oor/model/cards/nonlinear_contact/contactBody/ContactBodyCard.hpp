#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactMotion.hpp"
#include "oor/model/cards/nonlinear_contact/ContactParameters.hpp"
#include "oor/model/cards/nonlinear_contact/contactPatchSurface/ContactPatchSurfaceCard.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

// The Advance line of a ContactBody: the advanced options of the later versions of the format.
struct ContactBodyAdvance
{
    double smoothingAngle =
        60.0; // the angle (degrees) above which the smoothing detects a discontinuity (SOL 400, spline option)
    // how the surfaces of the body may contact (packed number, as secondaryContactOption of a ContactTable)
    std::int32_t contactOption = 0;
    std::int32_t midsideProjection = 0; // > 0: the mid-side grid points are projected onto the splines

    [[nodiscard]] bool operator==(const ContactBodyAdvance&) const noexcept = default;
};

// The Rigid line: the rigid body description.
struct ContactBodyRigid
{
    base::EntityId referenceNode = 0; // the grid point of the reference point of the body, or where a load is applied
    std::int32_t entityCount = 1;     // the number of geometric entities that describe the surface
    std::string name;                 // the name of the rigid body (24 characters at most, blank by default)

    [[nodiscard]] bool operator==(const ContactBodyRigid&) const = default;
};

// The BezierSurface entry: the control points of a Bezier surface of a rigid body.
struct ContactBodyBezier
{
    std::int32_t pointCount1 = 0;      // the points in the first direction
    std::int32_t pointCount2 = 0;      // the points in the second direction
    std::int32_t subdivisions1 = 0;    // the subdivisions in the first direction
    std::int32_t subdivisions2 = 0;    // the subdivisions in the second direction
    std::vector<base::EntityId> grids; // pointCount1 x pointCount2 grid points

    [[nodiscard]] bool operator==(const ContactBodyBezier&) const = default;
};

// The NurbsCurve and NurbsSurface entries: a NurbsSurface curve or surface of a rigid body. The format gives the header
// (pointCountU orderU subdivisions for a curve, pointCountU pointCountV orderU orderV subdivisionsU subdivisionsV NTRIM
// for a surface) and then the control points, the homogeneous coordinates, the knots and, for a surface, the trimming
// curves, each list on lines of its own; the lines are kept as they are, field by field (the 7 fields after the first
// one of each line).
struct ContactBodyNurbs
{
    std::vector<std::array<ContactValue, 7>> lines; // the first is the line of the keyword

    [[nodiscard]] bool operator==(const ContactBodyNurbs&) const = default;
};

// One ContactBody card: a flexible or rigid contact body in 2D or 3D (SOLs 101, 400 and 700; the ContactBodyWithParams
// is the preferred form of SOL 400). A deformable body names the surface it is made of in surfaceId and has no more
// than the first line; a rigid one is described by the continuation lines. A ContactTable, ContactBodyChange or
// ContactBodyMove names the body by its id.
//
// Record:
//   ContactBody;id;dimension;behavior;surfaceId;contactKind;friction;splineSegmentsId;control;<keyed sections>
//     Advance;smoothingAngle;contactOption;midsideProjection
//     Rigid;referenceNode;entityCount;rigidBodyName
//     ApproachVelocity;approachAngularVelocity;approachAxis1;approachAxis2;approachAxis3;approachVelocity1;
//     approachVelocity2;approachVelocity3
//     Growth;growthFactor1;growthFactor2;growthFactor3;growthTable1;growthTable2;growthTable3
//     HeatTransfer;environmentFilmCoefficient;sinkTemperature;contactHeatTransferCoefficient;bodyTemperature;
//     nearContactConvectionCoefficient;nearContactNaturalConvectionCoefficient;thermalInterfaceKind;
//     nearContactNaturalConvectionExponent;emissivity;distanceDependentConvectionCoefficient;
//     nearContactNonlinearConvectionCoefficient;nearContactNonlinearConvectionExponent;
//     environmentNonlinearConvectionCoefficient;environmentNonlinearConvectionExponent;
//     environmentNaturalConvectionCoefficient;environmentNaturalConvectionExponent;additionalHeatCoefficient1;
//     additionalHeatCoefficient2
//     PatchSurface;patchCount;<patches: patchId;patchNode1;patchNode2;patchNode3;patchNode4>
//     BezierSurface;pointCount1;pointCount2;subdivisions1;subdivisions2;<controlPoints: controlPoint>
//     NurbsCurve;<curveData: curveDataValue>
//     NurbsSurface;<surfaceData: surfaceDataValue>
//   ContactBody;id;dimension;behavior;surfaceId;contactKind;friction;splineSegmentsId;control;loadNode;
//     angularVelocity;axisCosine1;axisCosine2;axisCosine3;rigidVelocity1;rigidVelocity2;rigidVelocity3; <keyed
//     sections> Advance;smoothingAngle;contactOption;midsideProjection Rigid;referenceNode;entityCount;rigidBodyName
//     ApproachVelocity;approachAngularVelocity;approachAxis1;approachAxis2;approachAxis3;approachVelocity1;
//     approachVelocity2;approachVelocity3
//     Growth;growthFactor1;growthFactor2;growthFactor3;growthTable1;growthTable2;growthTable3
//     HeatTransfer;environmentFilmCoefficient;sinkTemperature;contactHeatTransferCoefficient;bodyTemperature;
//     nearContactConvectionCoefficient;nearContactNaturalConvectionCoefficient;thermalInterfaceKind;
//     nearContactNaturalConvectionExponent;emissivity;distanceDependentConvectionCoefficient;
//     nearContactNonlinearConvectionCoefficient;nearContactNonlinearConvectionExponent;
//     environmentNonlinearConvectionCoefficient;environmentNonlinearConvectionExponent;
//     environmentNaturalConvectionCoefficient;environmentNaturalConvectionExponent;additionalHeatCoefficient1;
//     additionalHeatCoefficient2 PatchSurface;patchCount;<patches: patchId;patchNode1;patchNode2;patchNode3;patchNode4>
//     BezierSurface;pointCount1;pointCount2;subdivisions1;subdivisions2;<controlPoints: controlPoint>
//     NurbsCurve;<curveData: curveDataValue> NurbsSurface;<surfaceData: surfaceDataValue>
// The lines after the first one may be left out. Only one of PatchSurface, BezierSurface, NurbsCurve and NurbsSurface
// describes a rigid surface (Rigid may go with any of them, once). The SOL 700 form has id, dimension, behavior and
// surfaceId only.
struct ContactBodyCard
{
    // id: unique among ContactBody, ContactBodyWithParams, ContactFaceRegion and ContactNodeRegion
    base::EntityId id = 0;
    std::string dimension = "ThreeDimensional"; // 2D or 3D
    std::string behavior =
        "Deformable"; // AxialDeformationLoad, Rigid, Symmetric (a symmetry body) or HeatTransfer (a heat-rigid body)
    base::EntityId surfaceId =
        // a ContactElemSurface or ContactPropertyRegion (deformable body); for SOL 700 also a ContactBoxRegion,
        // ContactMaterialRegion, ContactSegment, ContactNodeRegion or ContactEllipsoidList
        0;
    std::int32_t contactKind =
        0;                 // 0 each body against the other, 2 double-sided contact with optimisation of the constraints
    ContactValue friction; // the friction coefficient, or the ID of a table of it; blank: 0.0
    std::int32_t splineSegmentsId =
        // > 0: smoothing of the surface by splines, the SlidelineSegments of the discontinuities (< 0: and automatic
        // edges)
        0;
    std::int32_t control = 0; // -1 position control, 0 velocity control, a grid point number for load control

    ContactMotion motion;                              // the line of the loads and velocities
    std::optional<ContactBodyAdvance> advance;         // Advance
    std::optional<ContactBodyRigid> rigid;             // Rigid
    std::optional<ContactApproach> approach;           // ApproachVelocity
    std::optional<ContactGrowth> growth;               // Growth
    std::optional<std::vector<ContactParameter>> heat; // HeatTransfer: the named fields of its three lines
    std::optional<std::vector<ContactPatch>> patches;  // PatchSurface
    std::optional<ContactBodyBezier> bezier;           // BezierSurface
    std::optional<ContactBodyNurbs> nurbs2d;           // NurbsCurve
    std::optional<ContactBodyNurbs> nurbs;             // NurbsSurface
};

} // namespace oor::model
