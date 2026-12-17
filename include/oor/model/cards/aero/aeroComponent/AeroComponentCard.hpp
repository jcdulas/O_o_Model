#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace oor::model
{

enum class AeroComponentListType : std::uint8_t
{
    // aerodynamic: the IDs are aerodynamic elements (AeroLiftingPanel, AeroBody, AeroMachBoxPanel, AeroStripPanel,
    // AeroPistonPanel), the component is all their boxes
    AeroPanel,
    // aerodynamic: the IDs are AeroBoxList cards (the boxes of a DLM model; an AeroControlSurface may share the list)
    AeroBoxList,
    ComponentId, // aerodynamic: the IDs are component numbers of the AeroQuad4 and AeroTria3 elements of a mesh
    NodeSet      // structural: the IDs are IdList cards that list grid points
};

inline constexpr std::array<std::string_view, 4> AERO_COMPONENT_LIST_TYPE_WORDS{"AeroPanels", "AeroBoxList",
                                                                                "ComponentId", "IdList"};

// One AeroComponent card: a component of the aerodynamic or structural model that a monitor point
// (MonitorIntegratedLoad, MonitorDisplacement) or an external spline integrates over.
//
// Record: AeroComponent;name;listKind;<lists: listId>
// The list runs from field 3 to the last field used, with no blank between two IDs; the IDs are on the continuation
// lines from listId7 on and the format draws no limit. A Through is not part of the layout, so the card refuses
// one. At least one ID is given. A card has one listKind, so a card is either structural (IdList) or aerodynamic
// (the other three); the format forbids mixing the two in one component, which a single card cannot do
// (AeroComponentUnion joins components, and keeping the two classes apart there is a check between cards).
//
// The component has no number: its name (one to eight characters, kept as written and matched without regard to the
// case) is its key, and the component of a MonitorIntegratedLoad or a MonitorDisplacement and the labels of an
// AeroComponentUnion must match one. The name must be unique among all the AeroComponent and AeroComponentUnion cards;
// the card does not refuse a repeat, a check between cards does. The IDs name the card of the listKind: IdList an
// IdList card, AeroBoxList an AeroBoxList card, aerodynamic panel or body an aerodynamic element. ComponentId names
// nothing a card of the model owns, so those IDs are plain numbers: not visited and not looked up.
struct AeroComponentCard
{
    std::string name; // up to eight characters
    AeroComponentListType listKind = AeroComponentListType::AeroPanel;
    std::vector<base::EntityId> ids;

    [[nodiscard]] bool operator==(const AeroComponentCard&) const noexcept = default;
};

} // namespace oor::model
