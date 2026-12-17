#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// The bulk viscosity type of a BulkViscosityMat card.
enum class BulkViscosityMatType : std::uint8_t
{
    Standard, // the default: the standard model
    Enhanced  // the enhanced model
};

// One BulkViscosityMat card: the bulk viscosity of a material (SOL 700). The material is a basic one: the IsoMat,
// AnisoMat2D, OrthoMat2D, OrthoMat3DNonlinear or HyperelasticMat with the same ID.
//
// Record: BulkViscosityMat;id;bulkViscosityKind;quadraticBulkViscosity;linearBulkViscosity;compressionScale;
//     membraneDamping;initialMetricRelaxation
// quadraticBulkViscosity and linearBulkViscosity are the quadratic and the linear coefficients (0.0 and 1.0 when
// blank). compressionScale (1.0) scales the compressive stresses of membrane shell elements, 0.0 making a tension only
// material; membraneDamping (0.0) is the damping applied to their stresses (0.05 for 5%); initialMetricRelaxation
// (1.0E-3) is the relaxation factor of the Initial Metric Method, greater than 0.0 and less than 1.0.
struct BulkViscosityMatCard
{
    static constexpr double DEFAULT_INITIAL_METRIC_RELAXATION = 1.0e-3;

    base::EntityId id = 0; // the material that the card extends
    BulkViscosityMatType bulkViscosityKind = BulkViscosityMatType::Standard;
    double quadraticBulkViscosity = 0.0;
    double linearBulkViscosity = 1.0;
    double compressionScale = 1.0;
    double membraneDamping = 0.0;
    double initialMetricRelaxation = DEFAULT_INITIAL_METRIC_RELAXATION;
};

} // namespace oor::model
