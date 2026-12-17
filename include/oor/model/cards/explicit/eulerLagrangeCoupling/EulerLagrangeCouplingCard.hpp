#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The couplingType of an EulerLagrangeCoupling (field 8): the standard Euler-Lagrange interaction, or the variant tuned
// for air bags (inflow through a porous surface only into an element that already holds gas, and almost empty elements
// are removed).
enum class EulerLagrangeCouplingType : std::uint8_t
{
    Standard,
    Airbag
};
inline constexpr std::array<std::string_view, 2> EULER_LAGRANGE_COUPLING_TYPE_WORDS{"Standard", "AirbagCoupling"};

// An EulerLagrangeCoupling that is never deactivated has this deactivationTime.
inline constexpr double EULER_LAGRANGE_COUPLING_DEFAULT_DEACTIVATION_TIME = 1.0E20;

// One EulerLagrangeCoupling card (SOL 700): a general coupling surface, the interface between an Eulerian domain
// (finite volume) and a Lagrangian one (finite elements). It is the largest card of the Euler-Lagrange coupling and it
// names most of the others: the surface itself, the porosity, the options, the inflators, the initial gas, the Euler
// mesh.
//
// Record: EulerLagrangeCoupling;id;surfaceId;cover;reverseNormals;checkNormals;porosityId;optionId;couplingType;
//     inflatorId;heatTransferId;staticFriction;kineticFriction;frictionDecay;initialGasId;elemSetId;meshId;
//     deactivationTime;failedSegmentFlowId;hydrostaticId;skinFriction;cohesiveFrictionSetId
// The grid cuts the name of the last field in two cells; it is cohesiveFrictionSetId (the description calls it that).
// No other entry of the format is called EulerLagrangeCoupling, so there is nothing to tell it apart from.
//
// surfaceId is a ContactElemSurface, ContactBoxRegion, ContactPropertyRegion, ContactMaterialRegion or ContactSegment
// (or a ContactNodeRegion of SOL 700): the ContactSurface kind. porosityId, optionId, inflatorId, heatTransferId and
// cohesiveFrictionSetId name a set of cards (GasBagLeakage, CouplingOptions, InflatorInlet, GasBagHeatTransfer and
// CouplingCohesiveFriction cards that share the number; for GasBagHeatTransfer the target is
// ReferenceTarget::HeatLossSet). initialGasId is an InitialGasComposition, elemSetId an IdList (the Euler elements of
// this surface), meshId an EulerMeshGenerator (the Euler mesh of this surface; the format says only one of the two may
// be given), failedSegmentFlowId a CouplingFailedSegmentFlow and hydrostaticId an EulerHydrostaticPreset. Blank and 0
// are the same for each of them: 0 here, None in Python.
//
// staticFriction, kineticFriction and frictionDecay are the static and kinetic friction coefficients and the
// exponential decay of a Coulomb law, the skinFriction a skin friction. deactivationTime is the time at which the
// surface and its Euler mesh are deactivated.
struct EulerLagrangeCouplingCard
{
    base::EntityId id = 0;        // the number of the card
    base::EntityId surfaceId = 0; // the coupling surface
    CoverSide cover = CoverSide::Inside;
    Switch reverseNormals = Switch::On; // reverseNormals: flip the segment normals when the volume would be negative
    Switch checkNormals = Switch::On;   // checkNormals: verify the direction of the segment normals
    base::EntityId porosityId = 0;      // a set of GasBagLeakage cards
    base::EntityId optionId = 0;        // a set of CouplingOptions cards
    EulerLagrangeCouplingType couplingType = EulerLagrangeCouplingType::Standard;
    base::EntityId inflatorId = 0;     // a set of InflatorInlet cards
    base::EntityId heatTransferId = 0; // a set of GasBagHeatTransfer cards
    double staticFriction = 0.0;       // static friction coefficient
    double kineticFriction = 0.0;      // kinetic friction coefficient
    double frictionDecay = 0.0;        // exponential decay coefficient
    base::EntityId initialGasId = 0;   // an InitialGasComposition
    base::EntityId elemSetId = 0;      // an IdList of Euler elements
    base::EntityId meshId = 0;         // an EulerMeshGenerator
    double deactivationTime = EULER_LAGRANGE_COUPLING_DEFAULT_DEACTIVATION_TIME;
    base::EntityId failedSegmentFlowId = 0;   // a CouplingFailedSegmentFlow
    base::EntityId hydrostaticId = 0;         // an EulerHydrostaticPreset
    double skinFriction = 0.0;                // skin friction value
    base::EntityId cohesiveFrictionSetId = 0; // a set of CouplingCohesiveFriction cards
};

} // namespace oor::model
