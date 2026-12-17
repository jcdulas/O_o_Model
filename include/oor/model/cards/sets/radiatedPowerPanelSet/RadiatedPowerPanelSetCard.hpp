#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One panel of a RadiatedPowerPanelSet: its label and the TypedIdList that lists its elements or properties.
struct RadiatedPowerPanel
{
    std::string name; // panelName<i>: the label that a Case Control SetDefinition of panels (the RadiatedPowerOutput
                      // command) names, as written
    base::EntityId setId = 0; // panelSetId<i>: a TypedIdList

    [[nodiscard]] bool operator==(const RadiatedPowerPanel&) const noexcept = default;
};

// One RadiatedPowerPanelSet card (equivalent radiated power): any number of panels, each a label and the TypedIdList
// of the elements or the properties that make it up.
//
// Record: RadiatedPowerPanelSet;<panels: panelName;panelSetId>
// The pairs follow each other, four to a line (the fifth is in field 9). Both parts of a pair are required. A label has
// one to eight characters that every format can hold (no blank, comma, dollar sign or quote) and is kept as written;
// the format does not say that the labels of a deck differ, so two panels may share one. The TypedIdList
// may be a set of properties or of elements: it is a reference to the sets (ReferenceTarget::Set), whatever the
// TypedIdList lists. The card has no ID of its own (IdSpace::None) and a deck may have several.
struct RadiatedPowerPanelSetCard
{
    std::vector<RadiatedPowerPanel> panels;

    [[nodiscard]] bool operator==(const RadiatedPowerPanelSetCard&) const noexcept = default;
};

} // namespace oor::model
