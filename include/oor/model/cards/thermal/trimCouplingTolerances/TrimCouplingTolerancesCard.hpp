#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The interface coupling type a TrimCouplingTolerances gives the tolerances of (the couplingKind field). The first five
// are the interface kinds of a TrimComponentCoupling (glued, sliding, open, impervious, air gap); TrimSurface and
// Interface are the two that a 1D analytical trim component (TrimComponentCoupling1D) needs. The enumerators are
// numbered in the order of TRIM_TOLERANCES_TYPE_WORDS.
enum class TrimCouplingTolerancesType : std::uint8_t
{
    Sglued,
    Sslide,
    Sopen,
    Simper,
    Sairgap,
    Trmsur, // the distance between the top and the bottom PlotSurface surfaces of a 1D trim
    Interf  // the distance between the structure or the cavity and the top surface of a 1D trim
};

inline constexpr std::array<std::string_view, 7> TRIM_TOLERANCES_TYPE_WORDS{
    "SolidGlued", "SolidSlide", "SolidOpen", "SimplePerforation", "SolidAirGap", "TrimSurface", "Interface"};

// The defaults the format gives: the relative tolerance, and the absolute tolerance of the first projection (the others
// default to the one before them).
inline constexpr double TRIM_TOLERANCES_DEFAULT_RELATIVE = 0.1;
inline constexpr double TRIM_TOLERANCES_DEFAULT_GAP = 0.01;

// One TrimCouplingTolerances card: the tolerances with which the interface coupling matrices of a trim component are
// computed when the meshes at the interface do not match. One card gives them for one interface coupling type
// (couplingKind) of the trim component id (and of its region regionId), so a component has one card for each type it
// needs; with a TrimComponentCoupling it is optional, with a TrimComponentCoupling1D the two cards TrimSurface and
// Interface are required. For a TrimComponentCoupling type (SolidGlued, SolidSlide, SolidOpen, SimplePerforation,
// SolidAirGap) the card matches the TrimComponentCoupling of the same id and regionId, and its couplingKind must name a
// set that card gives (a rule between cards).
//
// Record: TrimCouplingTolerances;id;couplingKind;relativeTolerance;gapTolerance1;gapTolerance2;gapTolerance3;
//     gapTolerance4;regionId
//
// id is the number of the trim component, a plain integer shared by the cards of the component (IdSpace::Group).
// couplingKind is required. relativeTolerance is the relative tolerance for the acceptance in the plane, in the element
// and in the normal direction (greater than zero, 0.1 when blank). gapTolerance1 is the absolute tolerance of the first
// projection of a surface on another (greater than zero, 0.01 when blank) and gapTolerance2 to gapTolerance4 those of
// the next projections of the grids that are still not projected; each defaults to the one before it, so a blank one is
// stored resolved and always written. regionId is the region of the component, 0 when blank.
struct TrimCouplingTolerancesCard
{
    base::EntityId id = 0; // the trim component, shared by its cards
    TrimCouplingTolerancesType couplingKind = TrimCouplingTolerancesType::Sglued;
    double relativeTolerance = TRIM_TOLERANCES_DEFAULT_RELATIVE;
    double gapTolerance1 = TRIM_TOLERANCES_DEFAULT_GAP;
    double gapTolerance2 = TRIM_TOLERANCES_DEFAULT_GAP; // resolved: the value of gapTolerance1 when blank
    double gapTolerance3 = TRIM_TOLERANCES_DEFAULT_GAP; // resolved: the value of gapTolerance2 when blank
    double gapTolerance4 = TRIM_TOLERANCES_DEFAULT_GAP; // resolved: the value of gapTolerance3 when blank
    base::EntityId regionId = 0;                        // the region of the component, 0 when blank

    [[nodiscard]] bool operator==(const TrimCouplingTolerancesCard&) const noexcept = default;
};

} // namespace oor::model
