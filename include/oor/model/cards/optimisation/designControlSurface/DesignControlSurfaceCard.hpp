#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>

namespace oor::model
{

// One DesignControlSurface card: the setting of a control surface in a trim case as a design variable times a
// coefficient.
//
// Record: DesignControlSurface;id;controlSurfaceLabel;trimId;designVarId;coefficient
//   control surface setting = coefficient * (design variable designVarId)
//
// controlSurfaceLabel is the label of the AeroControlSurface that is designed: a name, which the card keeps as written
// and which the checks and the design match without regard to the case, not an ID, so nothing visits it (the
// AeroControlSurface must also appear on the AeroTrim that trimId names, a rule between cards). trimId is the AeroTrim
// (or AeroTrim2) of the single subcase the setting is for and designVarId a DesignVar that no other designed property
// uses. coefficient has no default. The ID is unique among the DesignControlSurface cards (IdSpace::PerCardType).
struct DesignControlSurfaceCard
{
    base::EntityId id = 0;
    std::string controlSurfaceLabel; // 1 to 8 characters, as written
    base::EntityId trimId = 0;
    base::EntityId designVarId = 0;
    double coefficient = 0.0;

    [[nodiscard]] bool operator==(const DesignControlSurfaceCard&) const noexcept = default;
};

} // namespace oor::model
