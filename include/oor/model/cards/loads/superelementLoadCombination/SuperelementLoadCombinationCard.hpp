#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One term of a SuperelementLoadCombination card: the scale factor termScaleFactor<i> and the number loadIds<i> of the
// load vector it applies to.
struct SuperelementLoadCombinationTerm
{
    double scale = 0.0;        // termScaleFactor<i>
    base::EntityId loadId = 0; // loadIds<i>: the excitationId of a StaticLoadSequence card

    [[nodiscard]] bool operator==(const SuperelementLoadCombinationTerm&) const noexcept = default;
};

// One SuperelementLoadCombination card: a static load that combines the load vectors the StaticLoadSequence cards
// define for a superelement (non-linear static analysis, SOL 106 and 153). The Case Control SuperelementLoadCombination
// = id selects it in the residual subcases.
//
// Record: SuperelementLoadCombination;id;scaleFactor;<terms: termScaleFactor;loadId>
// The load is scaleFactor times the sum of termScaleFactor<i> times the vector loadIds<i>. The pairs follow each other
// from field 3, over as many continuation lines as needed; at least one is given. A loadIds<i> is the excitationId of
// a StaticLoadSequence card selected by LoadSequenceSelection, the way a dynamic load names its excitation. A
// SuperelementLoadCombination may name no ID that another SuperelementLoadCombination defines: a rule between cards,
// not checked here. The card is filed like LoadCombination, in the category Load and among the sets of loads by its id
// (IdSpace::Group); the format shows it among the aeroelastic cards only because of where it sits in the book.
struct SuperelementLoadCombinationCard
{
    base::EntityId id = 0;
    double scaleFactor = 0.0; // the overall scale factor
    std::vector<SuperelementLoadCombinationTerm> terms;
};

} // namespace oor::model
