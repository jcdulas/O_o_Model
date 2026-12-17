#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// The defaults of the integer options of a CrackClosureCrack. The format lists the numbers it gives a meaning to:
// propagationKind 0 (no crack propagation) or 2 (direct propagation), growthMethod 1 (remeshing, said to be
// unavailable) or 2 (release the tyings or the glued contact), incrementMethod 1 (a fixed increment or a user
// subroutine) and growthCriterion 1 (the maximum hoop stress criterion). The format is not consistent about them (an
// incrementMethod of 2 also appears), so the lists are not read as the complete set: the card keeps any non-negative
// integer and a check of the model may say which ones the solver knows.
inline constexpr std::int32_t CRACK_CLOSURE_DEFAULT_PROPAGATION = 0;
inline constexpr std::int32_t CRACK_CLOSURE_DEFAULT_GROWTH = 2;
inline constexpr std::int32_t CRACK_CLOSURE_DEFAULT_INCREMENT = 1;
inline constexpr std::int32_t CRACK_CLOSURE_DEFAULT_METHOD = 1;

// One CrackClosureCrack card (SOL 400): a crack for the virtual crack closure technique, with the options of its
// growth, the resistance of the material and the grid points of the crack front.
//
// Record: CrackClosureCrack;setId;crackId;propagationKind;growthMethod;incrementMethod;growthCriterion;
//     growthIncrement;growthResistance;growthResistanceII;growthResistanceIII;growthIncrementTableId;
//     growthResistanceTableId;growthResistanceIITableId;growthResistanceIIITableId;<nodes: node>
// ID is the number of the crack set that a Case Control CrackClosureCrack command names; many cards share it, so it is
// a set ID (IdSpace::Group). crackId numbers the crack inside the set (1 when blank); that two cracks of a set have
// different IDCRs is a rule between the cards. propagationKind, growthMethod, incrementMethod and growthCriterion
// default to 0, 2, 1 and 1. growthIncrement is the growth increment, growthResistance the resistance to growth (mode I;
// growthResistanceII and growthResistanceIII are modes II and III) and each may be scaled by a table,
// growthIncrementTableId, growthResistanceTableId, growthResistanceIITableId and growthResistanceIIITableId (a
// TableMaterial; the format also allows a TableOneVariable, TableMultiVariableOrdered or TableMultiVariableByPoint,
// which no step types, so such a table is reported unresolved). A blank real is 0.0 and a blank table is 0 (no table).
//
// The crack front is either a list of grid points (`grids`: IDs, "a Through b" and "a Through b By n", kept as written)
// or the TypedIdList that lists them (`gridSet`, written as node1 = -ID and then nothing else on the card): exactly one
// of the two. The format does not limit the direction of a range, so a range may go down.
//
// Lines 2 and 3 are always written, because the format forbids a blank line there: a zero stands in the first
// field of each when nothing else does. The seventh and eighth fields of the first line are unused; a common deck puts
// a value in the eighth one, so a value there is read and dropped (the card does not keep it). A value in the unused
// fields of lines 2 and 3 is refused.
struct CrackClosureCrackCard
{
    base::EntityId setId = 0;
    base::EntityId crackId = 1;
    std::int32_t propagationKind = CRACK_CLOSURE_DEFAULT_PROPAGATION;
    std::int32_t growthMethod = CRACK_CLOSURE_DEFAULT_GROWTH;
    std::int32_t incrementMethod = CRACK_CLOSURE_DEFAULT_INCREMENT;
    std::int32_t growthCriterion = CRACK_CLOSURE_DEFAULT_METHOD;
    double growthIncrement = 0.0;
    double growthResistance = 0.0;
    double growthResistanceII = 0.0;
    double growthResistanceIII = 0.0;
    base::EntityId growthIncrementTableId = 0;
    base::EntityId growthResistanceTableId = 0;
    base::EntityId growthResistanceIITableId = 0;
    base::EntityId growthResistanceIIITableId = 0;
    base::EntityId nodeSetId = 0;  // the TypedIdList of the crack front, 0 when the front is `grids`
    std::vector<ContactRun> nodes; // the crack front, empty when it is the TypedIdList `gridSet`

    [[nodiscard]] bool operator==(const CrackClosureCrackCard&) const noexcept = default;
};

} // namespace oor::model
