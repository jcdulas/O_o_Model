#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One entry of the list of properties of a CompPropIntegration: a single propId (first == last) or "first through last
// [increment by]". `by` is stored resolved (1 for a range that goes up, -1 for one that goes down, when increment is
// left out) and written only when it is not that default.
struct CompPropIntegrationRun
{
    base::EntityId first = 0;
    base::EntityId last = 0;
    base::EntityId increment = 1;

    [[nodiscard]] bool isRange() const noexcept { return first != last; }
    [[nodiscard]] bool operator==(const CompPropIntegrationRun&) const noexcept = default;
};

// One CompPropIntegration card (SOL 400): the through-the-thickness integration procedure of the composite shells whose
// CompProp or CompPropGlobal is in the list.
//
// Record: CompPropIntegration;integration;<propIds: propId>
//
// integration is 1 (every material behaviour through the thickness, the default), 2 (linear elastic material, fast
// integration, no thermal strains and no temperature dependent properties) or 3 (linear elastic, fast integration). The
// card has no ID of its own (IdSpace::None): a deck may have many, and the format makes it an error when two of them
// give one propId different integration values (a rule between cards).
//
// A propId is 1 to 9 999 999. The ends of a Through range name properties, but the list inside the range need not be
// continuous: the ends are references that may name nothing, and the properties between them are the ones that exist.
// ToKeyword is read as through (the format writes it in two of its forms) and is written through. A range may go down;
// increment then is negative. All, which stands for every CompProp and CompPropGlobal, is the whole list.
struct CompPropIntegrationCard
{
    int integration = 1; // integration
    bool all = false;    // the All form: no runs
    std::vector<CompPropIntegrationRun> runs;

    [[nodiscard]] bool operator==(const CompPropIntegrationCard&) const noexcept = default;
};

} // namespace oor::model
