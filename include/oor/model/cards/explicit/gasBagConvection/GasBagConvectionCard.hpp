#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// One GasBagConvection card (SOL 700): the heat transfer through convection from an air bag to its environment, through
// the surface of an EulerLagrangeCoupling or a GasBag. A GasBagHeatTransfer names it (its modelId, with the type
// GasBagConvection). It can be used with Euler only with the single material hydrodynamic solver and a
// GammaLawStateEquation equation of state, and energy leaves the bag only while it is warmer than the environment:
// rules of the model, not of the card.
//
// Record: GasBagConvection;id;coefficient;coefficientTableId;environmentTemperature
// id is the number of the card, unique among the GasBagConvection cards. The convection coefficient is a constant
// (coefficient, a real of zero or more) or a function of time (coefficientTableId, the number of a TableDynamic), and
// the format says that one of the two must be given: the card holds exactly one of them (a card that gives both does
// not say which applies, and is refused). A constant of 0.0 is a coefficient, not a blank, which is why the constant is
// optional and the table is a plain ID that is 0 when blank. environmentTemperature is the temperature of the
// environment, above zero and required.
struct GasBagConvectionCard
{
    base::EntityId id = 0;                 // the number of the card
    std::optional<double> coefficient;     // the constant coefficient, none when the table is given
    // a TableDynamic of the coefficient against time, 0 when the constant is given
    base::EntityId coefficientTableId = 0;
    double environmentTemperature = 0.0;   // the temperature of the environment
};

} // namespace oor::model
