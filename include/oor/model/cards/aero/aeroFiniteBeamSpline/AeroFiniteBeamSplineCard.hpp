#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/aero/AeroSupport.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// method of an AeroFiniteBeamSpline: the number of degrees of freedom the finite beam maps.
enum class AeroFiniteBeamSplineMethod : std::uint8_t
{
    Translations,            // FiniteBeamSpline3: the three translations only
    TranslationsAndRotations // FiniteBeamSpline6: all six degrees of freedom (the default)
};

inline constexpr std::array<std::string_view, 2> AERO_FINITE_BEAM_SPLINE_METHOD_WORDS{"FiniteBeamSpline3",
                                                                                      "FiniteBeamSpline6"};

// One AeroFiniteBeamSpline card: a finite beam spline that maps the motion of structural grid points to the boxes (or
// aerodynamic grid points) of an AeroBoxList through a beam it builds, in all six degrees of freedom or in the three
// translations.
//
// Record: AeroFiniteBeamSpline;id;aeroPanelId;aeroBoxListId;nodeSetId;linearFlexibility;bendingTorsionRatio;frameId;
//     usage;method;rotationFlexibility;bendingExtensionRatio;minBeamLengthRatio
// Fields 4, 9, 10 and 11 (the blank cells) are not used and must be blank; the card has 16 fields. aeroPanelId is the
//  aerodynamic panel (ReferenceTarget::AeroElement) that is interpolated and may be blank, unless the points come from
//  an AeroStripPanel or an AeroPistonPanel (an AeroBody body is not supported, and when the list spans several
//  AeroStripPanel or AeroPistonPanel any one of them is valid). The card cannot tell which case it is in, so
//  aeroPanelId is optional here (0 is blank). AeroBoxList (ReferenceTarget::AeroList) lists the boxes, the aerodynamic
//  grid points of an AeroNode mesh or, with the Mach box method, the (x, y) pairs of an AeroFactorList. nodeSetId is
//  the IdList or TypedIdList of structural grid points and frameId the rectangular system whose y axis is the axis of
//  the beam and whose planes are the planes of bending (0, the basic system, by default).
//
// The flexibilities and ratios, all with a static default: linearFlexibility and rotationFlexibility (the linear and
// rotational attachment flexibilities, zero or more, 0.0 each, zero meaning rigid attachment), bendingTorsionRatio
// (bending to torsional stiffness, positive, 1.0), bendingExtensionRatio (bending to extensional stiffness, positive,
// 1.0) and minBeamLengthRatio (the shortest beam as a fraction of the total length, positive, 0.01: a smaller value
// allows shorter beams and so more of them). usage is PointForceLoad, Displacement or Both (the default) and method
// FiniteBeamSpline3 or FiniteBeamSpline6 (the default).
struct AeroFiniteBeamSplineCard
{
    base::EntityId id = 0;
    base::EntityId aeroPanelId = 0;
    base::EntityId aeroBoxListId = 0;
    base::EntityId nodeSetId = 0;
    double linearFlexibility = 0.0;
    double bendingTorsionRatio = 1.0;
    base::EntityId frameId = 0;
    SplineUsage usage = SplineUsage::Both;
    AeroFiniteBeamSplineMethod method = AeroFiniteBeamSplineMethod::TranslationsAndRotations;
    double rotationFlexibility = 0.0;
    double bendingExtensionRatio = 1.0;
    double minBeamLengthRatio = 0.01;
};

} // namespace oor::model
