#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One RadiationPropTemperature card: the tables that make the radiation properties of a RadiationProp depend on
// temperature. The card is a companion of the RadiationProp of the same id, as an IsoMatTemperature is of an
// IsoMat: the quantity on the RadiationProp is always multiplied by the value of the table, so the tables are factors
// that stay between 0 and 1.
//
// Record: RadiationPropTemperature;id;absorptivityTableId;<emissivityTables: emissivityTableId>
// T(A) is the material table of the absorptivity and T(ei) that of the emissivity of the wave band i (the bands of the
// RadiationBands). A table field is blank or zero for a property that does not depend on temperature, and both are 0
// here, so the position in the list is kept: the table of band 3 is the third value even when bands 1 and 2 have none.
// The list goes up to the last field that is not blank (a trailing zero is not kept). The ID of the RadiationProp is
// the ID of the card (IdSpace::PerCardType: one RadiationPropTemperature for each RadiationProp); how many tables the
// list may have is the NUMBER of the RadiationBands, a rule between cards.
struct RadiationPropTemperatureCard
{
    base::EntityId id = 0;
    base::EntityId absorptivityTableId = 0;         // the material table of the absorptivity, 0 when blank
    std::vector<base::EntityId> emissivityTableIds; // the material table of the emissivity of each band, 0 where blank

    [[nodiscard]] bool operator==(const RadiationPropTemperatureCard&) const noexcept = default;
};

} // namespace oor::model
