#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace oor::model
{

// The number of parameters of an AdaptiveRefineCriterion. The layout has parameter1 to parameter6 (fields 3 to 8) while
// the field list goes to parameter8, but no criterion reads more than six and there is no place for a seventh on the
// first line of the card: the card has six.
inline constexpr std::size_t ADAPTIVE_CRITERION_PARAMETER_COUNT = 6;

// One AdaptiveRefineCriterion card: a criterion that picks the elements to refine in the adaptive mesh refinement of
// SOL 101 and 400. An AdaptiveRefineControl names it by id.
//
// Record: AdaptiveRefineCriterion;id;kind;parameter1;parameter2;parameter3;parameter4;parameter5;parameter6
// kind is the kind of criterion, 1 to 4, and is 1 when blank. The parameters are reals with no default; what each one
// means depends on the kind (the format lists the others as ignored):
//   kind 1  error indicator: an element is refined when the square of its error indicator (computed from the grid point
//           stresses) is at least parameter1 times the mean square of the indicator over the elements of its set.
//           parameter1 is a weight from 0 to 1; parameter2 to parameter6 are ignored.
//   kind 2  spherical region: every element with a node inside the sphere of centre (parameter1, parameter2,
//           parameter3), in basic coordinates, and radius parameter4 is refined; parameter5 and parameter6 are ignored.
//   kind 3  box aligned with the basic axes: the elements with a node inside the box whose corners are (parameter1,
//           parameter2, parameter3) and (parameter4, parameter5, parameter6) are refined (all six parameters are used).
//   kind 4  contact: the elements with a node in deformable contact, touching or touched, are refined; parameter1 to
//           parameter6 are ignored.
// A blank parameter is kept blank: a blank real is usually zero for the solver, and a zero is a legitimate centre or
// corner, so the card does not require the parameters its kind uses (a check of the model may ask for them). The values
// of the ignored parameters are kept as written.
//
// The text of the format gives kind as strictly between 1 and 4, its drawing as 1 to 4 (a lost sign); the drawing and
// the list of four criteria decide.
//
// The id is unique per card type (IdSpace::PerCardType, category AdaptivityCriterion); an AdaptiveRefineControl
// names it.
struct AdaptiveRefineCriterionCard
{
    base::EntityId id = 0;
    std::int32_t kind = 1;                                                            // 1 to 4
    std::array<std::optional<double>, ADAPTIVE_CRITERION_PARAMETER_COUNT>
        parameters; // parameter1 to parameter6, blank where nullopt
};

} // namespace oor::model
