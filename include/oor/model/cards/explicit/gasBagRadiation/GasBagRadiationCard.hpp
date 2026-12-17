#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// One GasBagRadiation card (SOL 700): the heat transfer through radiation from an air bag to its environment, through
// the surface of an EulerLagrangeCoupling or a GasBag. A GasBagHeatTransfer names it (its modelId, with the type
// GasBagRadiation). The rules of the GasBagConvection apply (Euler: the single material hydrodynamic solver and a
// GammaLawStateEquation equation of state; energy leaves the bag only while it is warmer than the environment): rules
// of the model, not of the card.
//
// Record: GasBagRadiation;id;emissivity;emissivityTableId;environmentTemperature;stefanBoltzmann
// (the grid of the format prints the second field as GASBMI-C; its description and the rest of the format say
// emissivity). id is the number of the card, unique among the GasBagRadiation cards. The gas emissivity is a constant
// (emissivity, a real of zero or more) or a function of time (emissivityTableId, the number of a TableDynamic), and the
// format says that one of the two must be given: the card holds exactly one of them, as a GasBagConvection does (a
// constant of 0.0 is a value, a blank is none). environmentTemperature is the temperature of the environment and
// stefanBoltzmann the Stefan-Boltzmann constant (the format spells it Stephan-Boltzman), both above zero and required.
// The members are named gasemic and gasemit, the format's emissivity and emissivityTableId without the hyphen.
struct GasBagRadiationCard
{
    base::EntityId id = 0;                // the number of the card
    std::optional<double> emissivity;     // the constant emissivity, none when the table is given
    // a TableDynamic of the emissivity against time, 0 when the constant is given
    base::EntityId emissivityTableId = 0;
    double environmentTemperature = 0.0;  // the temperature of the environment
    double stefanBoltzmann = 0.0;         // the Stefan-Boltzmann constant
};

} // namespace oor::model
