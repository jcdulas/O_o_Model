#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/EulerSolverType.hpp"

namespace oor::model
{

// One EulerProp card (SOL 700): the property of the Eulerian elements (SolidHexa and the elements an EulerMeshGenerator
// generates) that name its id. The elements that reference it use the Eulerian formulation.
//
// Record: EulerProp;id;matId;solverType
// matId is the number of an EulerMat card, the constitutive model of the material. The format calls it required, and
// then says that a blank or zero material makes the elements void, which the Riemann solvers refuse: the card reads a
// blank matId as 0, a void property, and refuses it for the types 1STORDER and 2NDORDER. solverType is Hydrodynamic
// when blank. Which material (one, or several for MultiMaterialHydrodynamic and MultiMaterialStrength) the elements may
// use depends on the type; that is a rule of the model, not of the card.
struct EulerPropCard
{
    base::EntityId id = 0;    // unique among the properties
    base::EntityId matId = 0; // an EulerMat, 0 for void elements
    EulerSolverType type = EulerSolverType::Hydro;
};

} // namespace oor::model
