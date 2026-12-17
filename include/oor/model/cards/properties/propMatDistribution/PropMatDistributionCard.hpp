#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/DistributedPropertyType.hpp"

#include <cstdint>
#include <utility>
#include <vector>

namespace oor::model
{

// One PropMatDistribution card: a spatial distribution of one material of a property. For each element it lists
// (elemId<i>) the material (elemMatId<i>) that replaces the material number materialIndex of the property propId, so
// the elements of one property can be made of different materials.
//
// Record: PropMatDistribution;id;type;propId;materialIndex;<entries: elemId;elemMatId>
// Four pairs make a line and a card goes on for as many lines as it has pairs; fields 5 to 8 are blank cells of the
//
// ID is the number of the entry, unique among the PropMatDistribution cards only. type is the card name of the property
// (the same ten as the PropDistribution: BarProp, BeamProp, Beam3Prop, CompProp, CompPropGlobal, RodProp,
// ShearPanelProp, ShellProp, SolidProp or TubeProp) and propId names a property of that kind. materialIndex says which
// of the materials of the property is replaced: a RodProp has one, so 1 is right; a ShellProp has matId1 to matId4, so
// 3 replaces matId3; for a CompProp or CompPropGlobal it is the number of the ply, counted from 1 in the order of the
// stack and not the globalPlyId. The format gives it the range 0 and up and the default 1, which the card keeps (the
// property decides what a number means, and the card cannot see its property). Each elemMatId is a material; the format
// asks for a material that is unique among the material cards.
//
// A card with no pair gives the elements nothing, so the property keeps its own materials: the card is kept. An element
// is listed at most once in a card; that another PropMatDistribution of the same propId and materialIndex does not list
// it again is a rule between cards that the card cannot see.
struct PropMatDistributionCard
{
    base::EntityId id = 0; // unique among the PropMatDistribution cards
    DistributedPropertyType type = DistributedPropertyType::ShellProp;
    base::EntityId propId = 0;
    std::int32_t materialIndex = 1;
    std::vector<std::pair<base::EntityId, base::EntityId>> entries; // (elemId, elemMatId)

    [[nodiscard]] bool operator==(const PropMatDistributionCard&) const noexcept = default;
};

} // namespace oor::model
