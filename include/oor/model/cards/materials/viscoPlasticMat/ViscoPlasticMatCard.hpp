#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// The creep model of a ViscoPlasticMat card.
enum class ViscoPlasticMatModel : std::uint8_t
{
    PowerLaw, // the power-law creep model (the default): a rate rateCoefficient * stress^stressExponent *
              // strain^strainExponent * temperature^temperatureExponent * time^timeExponent
    Anand     // AnandModel: the Anand solder creep model, nine constants
};

// One ViscoPlasticMat card: the viscoplastic or creep properties of the material of the IsoMat, AnisoMat2D,
// OrthoMat3DNonlinear or AnisoMat3D with the same ID (SOL 400).
//
// Record:
//   ViscoPlasticMat;id;model;preExponentialFactor;activationEnergy;stressMultiplier;strainRateSensitivity;
//     saturationCoefficient;saturationRateSensitivity;hardeningConstant;hardeningSensitivity;
//     initialDeformationResistance
//   ViscoPlasticMat;id;rateCoefficient;rateTableId;stressExponent;strainExponent;temperatureExponent;timeExponent;
//     userSubroutineFlag
// The first form is the Anand solder creep model (model is AnandModel), the second the power law (the default).
// rateCoefficient is the coefficient of the rate (1.0 when rateTableId, the TableOneVariable, TableMultiVariableOrdered
// or TableMultiVariableByPoint that carries the dependence on stress, strain, temperature and time, already holds it;
// 0.0, or blank as in a common deck, asks for the user subroutine crplaw, and then stressExponent to timeExponent are
// ignored). rateTableId is 0 when blank and names a TableOneVariable, TableMultiVariableOrdered or
// TableMultiVariableByPoint (a reference of the target MultiDimensionalTable). stressExponent, strainExponent,
// temperatureExponent and timeExponent are 0.0 when blank and userSubroutineFlag is 0 (1 asks for the user subroutine).
// The nine constants of the Anand model have no default.
struct ViscoPlasticMatCard
{
    static constexpr std::size_t ANAND_CONSTANTS = 9;

    base::EntityId id = 0; // the material that the card extends
    ViscoPlasticMatModel model = ViscoPlasticMatModel::PowerLaw;
    // Power law
    double rateCoefficient = 0.0;
    base::EntityId rateTableId = 0;
    double stressExponent = 0.0;
    double strainExponent = 0.0;
    double temperatureExponent = 0.0;
    double timeExponent = 0.0;
    int userSubroutineFlag = 0;
    // Anand: preExponentialFactor, activationEnergy, stressMultiplier, strainRateSensitivity, saturationCoefficient,
    // saturationRateSensitivity, hardeningConstant, hardeningSensitivity, initialDeformationResistance
    std::array<double, ANAND_CONSTANTS> anand{};
};

} // namespace oor::model
