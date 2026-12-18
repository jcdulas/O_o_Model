#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/ArbitrarySection.hpp"

#include <vector>

namespace oor::model
{

// One BarArbitrarySectionProp card: the arbitrary cross-section of a Bar2, described by the points of a set of
// GeomPoint cards. The theory that computes the section properties is the one of the BeamArbitrarySectionProp.
//
// Record: BarArbitrarySectionProp;id;matId;form;nonStructMass;description
//
// form is GeneralSection (general section: an outer perimeter, inner ones), OpenProfile (open profile) or ClosedProfile
// (closed profile): no default. nonStructMass, the non-structural mass per unit length, is a field of the first line
// (0.0 when blank) and also a keyword of the description: a card gives it in one place, not both. The items are kept in
// the order of the card, parsed (`ArbitrarySectionItem`); the keywords are outerPerimeter, innerPerimeter, branch,
// thickness and nonStructMass, each with the (id) the format
//  gives it, and the form says which an item may be
// (`checkSectionItems`: innerPerimeter for GeneralSection, branch and thickness for OpenProfile and ClosedProfile). The
// section needs an outerPerimeter; that OpenProfile and ClosedProfile sections have a thickness without points as the
// thickness of the segments that have none, that the points of a segment are in the sets, and the rest of the geometry
// are rules the checks of the model keep. The ID is in the space of all the properties (the format
//  asks it to be unique among BarProp, BarShapeProp and BarArbitrarySectionProp, which is a rule between
// cards).
struct BarArbitrarySectionPropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    ArbitrarySectionForm form = ArbitrarySectionForm::General;
    double nonStructMass = 0.0; // the nonStructMass field; a nonStructMass item of the description is in `items`
    std::vector<ArbitrarySectionItem> items;

    [[nodiscard]] bool operator==(const BarArbitrarySectionPropCard&) const noexcept = default;
};

} // namespace oor::model
