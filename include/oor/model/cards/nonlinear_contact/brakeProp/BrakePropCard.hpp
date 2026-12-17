#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// One BrakeProp card (SOL 400): the property of a brake system for the brake squeal analysis, named by a BrakeSystem.
//
// Record: BrakeProp;id;<parameters: parameterName;parameterValue>
// The card is a list of NAME and parameterValue pairs that starts in field 3 (field 2 is blank) and goes on from the
// first field of each continuation line. The format names three parameters, and a deck may give them in any order (the
// card keeps the values, not the order): areaStiffness (the penalty stiffness per unit area between the two surfaces:
// real, required when areaStiffnessTableId is 0), areaStiffnessTableId (a TableOneVariable, TableMultiVariableOrdered
// or TableMultiVariableByPoint that gives it as a function of temperature or position: integer, 0 when blank) and
// friction (the friction coefficient: real, 0.0 when blank takes it from the contact table). A parameter is given once.
//
// Choices of the card: the format gives no range, so areaStiffness must be greater than zero (a penalty stiffness) and
// friction may not be negative, as for the physical quantity they are. A parameter name that the format does not list
// is refused (the card stays text in tolerant mode).
struct BrakePropCard
{
    base::EntityId id = 0;                   // the number that a BrakeSystem names in BProp_ID
    std::optional<double> areaStiffness;     // areaStiffness: blank when areaStiffnessTableId gives the stiffness
    base::EntityId areaStiffnessTableId = 0; // areaStiffnessTableId: the TableOneVariable, TableMultiVariableOrdered or
                                             // TableMultiVariableByPoint of the stiffness, 0 when blank
    double friction = 0.0;                   // friction: 0.0 means the friction comes from the CONTACT Table option

    [[nodiscard]] bool operator==(const BrakePropCard&) const noexcept = default;
};

} // namespace oor::model
