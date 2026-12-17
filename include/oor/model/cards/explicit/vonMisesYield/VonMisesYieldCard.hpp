#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// What the stress-strain curve of a VonMisesYield (a TableDynamic) holds, the curveType field: engineering stress and
// strain (EngineeringStrain), true stress and true strain (True, the default), true stress and plastic strain
// (Plasticity) or plastic modulus and true stress (PowerModel). The solver works in true stress and plastic strain and
// converts the others.
enum class VonMisesYieldCurveType : std::uint8_t
{
    EngineeringStrain,
    TrueStrain,
    PlasticStrain,
    PlasticModulus
};
inline constexpr std::array<std::string_view, 4> VON_MISES_CURVE_TYPE_WORDS{"EngineeringStrain", "True", "Plasticity",
                                                                            "PowerModel"};

// One VonMisesYield card (SOL 700): the von Mises yield model with isotropic hardening. The hardening is bilinear (a
// yield stress and a hardening modulus) or piecewise linear (a stress-strain curve in a TableDynamic), and the yield
// stress may grow with the strain rate, by a TableDynamic of scale factors or by the Cowper-Symonds law. An EulerMat
// names the model in its id field.
//
// Record: VonMisesYield;id;yieldStress;hardeningModulus;tableId;curveType;rateScaleTableId;rateCoefficientD;
//     rateExponentP
// The two ways to give the curve exclude each other: with a tableId the yield stress comes from the curve and
// yieldStress stays blank, without one yieldStress is required and the curve is the bilinear one of yieldStress and
// hardeningModulus (0.0). curveType is True when blank and matters only with a tableId. For the rate effect,
// rateScaleTableId is the number of a TableDynamic of scale factors against the strain rate and then rateCoefficientD
// and rateExponentP must be blank or zero; without rateScaleTableId the Cowper-Symonds law uses rateCoefficientD and
// rateExponentP (not negative; zero for both is no rate effect). The solid elements use only yieldStress and the rule
// that the Young modulus be given for the Plasticity and PowerModel curves belongs to the material, not to the card.
struct VonMisesYieldCard
{
    base::EntityId id = 0;             // unique among the yield models
    std::optional<double> yieldStress; // yield stress; blank when tableId is given
    double hardeningModulus = 0.0;     // hardening modulus
    base::EntityId tableId = 0;        // a TableDynamic of stress against strain, 0 for the bilinear curve
    VonMisesYieldCurveType type = VonMisesYieldCurveType::TrueStrain;
    // a TableDynamic of the yield stress scale factor against strain rate, 0 for none
    base::EntityId rateScaleTableId = 0;
    double rateCoefficientD = 0.0; // Cowper-Symonds factor rateCoefficientD, not negative
    double rateExponentP = 0.0;    // Cowper-Symonds factor rateExponentP, not negative
};

} // namespace oor::model
