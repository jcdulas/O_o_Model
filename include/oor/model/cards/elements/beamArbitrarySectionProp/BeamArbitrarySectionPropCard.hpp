#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/ArbitrarySection.hpp"

#include <vector>

namespace oor::model
{

// One BeamArbitrarySectionProp card: the arbitrary cross-section of a Beam2 (or, with a Core or a Layer, of a Beam3),
// described by the points of a set of GeomPoint cards. Constant sections only.
//
// Record: BeamArbitrarySectionProp;id;matId;form;description
//
// form is GeneralSection (general section: an outer perimeter, inner ones), OpenProfile (open profile) or ClosedProfile
// (closed profile): no default. The items are kept in the order of the card, parsed (`ArbitrarySectionItem`); the
// keywords are outerPerimeter, outerMesh, innerPerimeter, branch, thickness, core, layer and nonStructMass, each with
// the (id) the format gives it, and the form says which an item may be (`checkSectionItems`: innerPerimeter for
// GeneralSection, branch, thickness, core and layer for OpenProfile and ClosedProfile, outerMesh alone). The section
// needs an outerPerimeter (or an outerMesh); that OpenProfile and ClosedProfile sections have a thickness without
// points as the thickness of the segments that have none, that the points of a segment are in the sets, and the rest of
// the geometry are rules the checks of the model keep. The ID is in the space of all the properties (the format asks it
// to be unique among BeamProp, BeamShapeProp, BeamLumpedAreaProp, BeamArbitrarySectionProp and Beam3Prop, which is a
// rule between cards).
struct BeamArbitrarySectionPropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    ArbitrarySectionForm form = ArbitrarySectionForm::General;
    std::vector<ArbitrarySectionItem> items;

    [[nodiscard]] bool operator==(const BeamArbitrarySectionPropCard&) const noexcept = default;
};

} // namespace oor::model
