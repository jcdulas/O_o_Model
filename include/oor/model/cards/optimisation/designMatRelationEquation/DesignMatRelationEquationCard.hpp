#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

// One DesignMatRelationEquation card: a field of a material as the value of a DesignEquation equation of design
// variables and constants.
//
// Record: DesignMatRelationEquation;id;kind;matId;fieldName;minValue;maxValue;equationId;<keyed sections>
//   DesignVar;<designVariables: designVarId>
//   DesignConstants;<constants: constantLabel>
// The equation receives the DVIDs and then the constants named by the LABLs, in that order, as its arguments. kind is
// the name of the material card (IsoMat, AnisoMat2D, OrthoMat2D, ...), fieldName the name of the field and minValue and
// maxValue its limits, as in the DesignMatRelationLinear (minValue blank is 1.0E-15 for a field that can only be
// positive, else -1.0E35: it depends on the field, so it stays blank here).
struct DesignMatRelationEquationCard
{
    static constexpr double NO_UPPER_LIMIT = 1.0e20;

    base::EntityId id = 0;    // unique among the DesignMatRelationEquation cards
    std::string kind;         // upper case
    base::EntityId matId = 0; // a material
    std::string name;         // fieldName, upper case
    std::optional<double> minValue;
    double maxValue = NO_UPPER_LIMIT;
    base::EntityId equationId = 0;            // the DesignEquation
    std::vector<base::EntityId> designVarIds; // designVarIds<i>
    // constantLabels<i>: constants of a DesignConstants or DesignFieldConstants card, matched without regard to case
    std::vector<std::string> labels;
};

} // namespace oor::model
