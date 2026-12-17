#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// The control surface of one strip of an AeroStripProp: the three ratios to the chord of the strip.
struct AeroStripPropStrip
{
    double hingeOffsetRatio = 0.0;  // hingeOffsetRatio<i>: hinge distance behind the quarter chord / strip chord
    double controlChordRatio = 0.0; // controlChordRatio<i>: control surface chord / strip chord (0.0: none)
    double gapRatio = 0.0;          // gapRatio<i>: control surface gap / strip chord (0.0: no slot flow)

    [[nodiscard]] bool operator==(const AeroStripPropStrip&) const noexcept = default;
};

// One AeroStripProp card: the properties of the strips of an AeroStripPanel panel (strip theory): the lift curve
// slope and lag function selections, and the control surface of every strip.
//
// Record: AeroStripProp;id;liftSlopeOption;liftSlopeListId;circulationOption;circulationListId;
//     <strips: hingeOffsetRatio;controlChordRatio;gapRatio>
// The strips are triples of fields (hingeOffsetRatio<i>, controlChordRatio<i>, gapRatio<i>) that run on from field 6
// without a gap, so the first triple ends the first line and the next ones fill the continuation lines eight fields to
// a line (field 9 is hingeOffsetRatio2, field 14 gapRatio3, field 15 hingeOffsetRatio4, and a triple may be split
// between two lines). The format gives the pattern but does not say how a triple that does not fit the end of a line is
// laid out; this card splits it between the two lines. One triple per strip of the AeroStripPanel that names the
// property, in the order of the strips (the count is a rule between the two cards, not of this one). Blank fields
// inside the list are not allowed and at least one strip is required (three fields per strip).
//
// liftSlopeOption selects the lift curve slope: 0 (default) is the theoretical 2*pi, -1 corrects data given for one
// Mach number with the Prandtl-Glauert rule, +1 takes the data for every Mach number of the AeroMachFreqTable or
// AeroMachFreqPairs cards as they are. Both data forms are in the AeroFactorList liftSlopeListId, which is required (>
// 0) when liftSlopeOption is not 0. circulationOption selects the lag function: 0 (default) is Theodorsen's C(k), 1 to
// 3 an approximation by that many exponential terms, whose coefficients are in the AeroFactorList circulationListId,
// required (> 0) when circulationOption is not 0; circulationOption must be 0 when liftSlopeOption is not 0.
//
// What a blank selector means for its list is not enforced in the other direction: a liftSlopeListId
// (circulationListId) given while liftSlopeOption (circulationOption) is 0 names a list that is not used, as
// AeroLiftingPanel keeps a spanDivisionListId next to a spanBoxCount. The format wants liftSlopeListId to be 0 when
// liftSlopeOption is 0, but a card that refused it could not be edited one field at a time in Python (liftSlopeOption
// and liftSlopeListId would each need the other one first). A reference check can report an unused list if it wants to.
//
// controlChordRatio<i> = 0.0 means the strip has no control surface and gapRatio<i> = 0.0 no slot flow; a gap between 0
// and 0.01 is raised to 0.01 by the aerodynamic solver, the card keeps the value as it was given. The three ratios are
// not negative.
struct AeroStripPropCard
{
    base::EntityId id = 0;
    std::int32_t liftSlopeOption = 0;     // -1, 0 or 1
    base::EntityId liftSlopeListId = 0;   // an AeroFactorList (0 when blank)
    std::int32_t circulationOption = 0;   // 0, 1, 2 or 3
    base::EntityId circulationListId = 0; // an AeroFactorList (0 when blank)
    std::vector<AeroStripPropStrip> strips;
};

} // namespace oor::model
