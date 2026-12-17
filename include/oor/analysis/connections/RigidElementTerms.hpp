#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/core/Model.hpp"

#include <cstdint>
#include <limits>
#include <vector>

namespace oor::analysis
{

// One grid point of a rigid element and what the element does there.
struct RigidTerm
{
    bool isIndependent = true;
    base::EntityId node = 0;
    std::int32_t components = 0; // the digits of the components, as one number; 0: none given
    double weight = std::numeric_limits<double>::quiet_NaN(); // RigidInterpolation only
};

// The thermal expansion of a rigid element: alphaCoefficient and referenceTemperature (NaN for RigidJoint and
// RigidSpline, which have none). The format of RigidBodyStar with the Lagrange method the element expands by
// alphaCoefficient times the difference between the mean temperature of its grid points and referenceTemperature, when
// the Case Control asks for a thermal load.
struct RigidThermal
{
    double alpha = std::numeric_limits<double>::quiet_NaN();
    double tref = std::numeric_limits<double>::quiet_NaN();
};

// The grid points of the rigid elements (RigidBodyMulti, RigidBodyStar, RigidInterpolation, RigidBar, RigidBarFromA,
// RigidRod, RigidSpline, RigidJoint, RigidTriaPlate, RigidTriaPlateFromA) with their roles and components, the
// independent ones first, then the dependent ones, in the order of the card. format: a RigidBodyStar has one
// independent grid point independentNode (all its components) and dependent dependentNode<i> with the components
// dependentComponents; a RigidInterpolation has a dependent reference grid point (referenceComponents) and independent
// points with weights and components, and the dependentMarker list of its dependent degrees of freedom; a RigidBar has
// independent components independentComponentsA and independentComponentsB and dependent ones componentsAtA and
// componentsAtB.
class RigidElementTerms
{
public:
    static constexpr std::int32_t ALL_COMPONENTS = 123456;

    // The terms of the rigid element at `location` (nothing for a card that is not a rigid element); `thermal`
    // (optional) gets its alphaCoefficient and referenceTemperature.
    [[nodiscard]] static std::vector<RigidTerm> of(const model::Model& model, model::CardLocation location,
                                                   RigidThermal* thermal = nullptr);
};

} // namespace oor::analysis
