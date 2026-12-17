#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/core/Model.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// The IDs one aerodynamic panel or body card takes: its id and the following IDs. The boxes of an AeroLiftingPanel are
// numbered from its id on (id to id + boxes - 1), and so are the strips of an AeroStripPanel and an AeroPistonPanel,
// the elements of an AeroBody and the (x, y) points of an AeroMachBoxPanel. A card always owns at least its id, even
// when the number of its boxes is not known (the AeroFactorList that gives it is missing): `countKnown` is then false
// and `boxCount` is 1.
struct AeroBoxRange
{
    base::EntityId panelId = 0; // the id of the card, its first box
    base::EntityId boxCount = 1;
    CardLocation location;
    bool countKnown = true;

    [[nodiscard]] base::EntityId lastBox() const noexcept { return panelId + boxCount - 1; }
};

// The ranges of every aerodynamic panel or body card of a model, by increasing id: which card owns an aerodynamic box.
// The spline and AeroBoxList cards name boxes (ReferenceTarget::AeroBox), and a renumbering of the aerodynamic panel or
// body cards moves them with their owner.
class AeroBoxRanges
{
public:
    explicit AeroBoxRanges(const Model& model);

    [[nodiscard]] const std::vector<AeroBoxRange>& ranges() const noexcept { return m_ranges; }
    // The range that holds the box (the card with the highest id not above it when ranges overlap), or null when no
    // card owns it.
    [[nodiscard]] const AeroBoxRange* owner(base::EntityId box) const noexcept;

private:
    std::vector<AeroBoxRange> m_ranges;
};

// How many boxes a division makes: `count` equal divisions when it is positive, else one less than the number of
// division points of the AeroFactorList `list` (0 when that list does not exist or has fewer than two points).
[[nodiscard]] base::EntityId divisionCount(const Model& model, std::int32_t count, base::EntityId list);

} // namespace oor::model
