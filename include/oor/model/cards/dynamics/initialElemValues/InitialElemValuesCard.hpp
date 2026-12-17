#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/InitialVariables.hpp"

#include <vector>

namespace oor::model
{

// One InitialElemValues card (SOL 700): the initial values of element variables of the elements of an IdList, at
// the start of the analysis. As the TransientInitialCondition, it is selected by the InitialConditionSelection command
// of Case Control and the cards of a set share its id. Elements that no InitialElemValues names start from zero, except
// the density, which starts at the reference density. An Euler element that an InitialElemValues and an
// EulerInitialRegions both name takes the InitialElemValues.
//
// Record: InitialElemValues;id;elementSetId;<variables: variableName;variableValue>
// The format draws the first two pairs and "-etc.-"; the pairs go on in the fields that follow (variableName3 and
// variableValue3 end the first line, the next pair opens the continuation line), and a blank field ends the list: the
// reader refuses a pair after a blank one instead of dropping it. elementSetId is the IdList of the elements (a
// reference to a set). The names are those the format gives for the Eulerian regions (VelocityX, VelocityY, VelocityZ,
// Density, SpecificInternalEnergy, ArtificialViscosity, Divergence, VoidFraction, MaterialFraction, MomentumX,
// MomentumY, MomentumZ) and, in this order, the radial velocity field (CenterX, CenterY, CenterZ, RadialVelocity,
// Decay), all numbers. An InitialElemValues may name the variables of Lagrangian elements too, which the format does
// not list, so any name of up to eight characters is kept as written (in capitals); the order of the radial names is
// not checked.
struct InitialElemValuesCard
{
    base::EntityId id = 0; // the set ID that InitialConditionSelection selects, shared by the cards of the set
    base::EntityId elementSetId = 0; // an IdList of the elements to initialize
    std::vector<InitialVariable> variables;
};

} // namespace oor::model
