#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/DistributedPropertyType.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace oor::model
{

// One PropDistribution card: a spatial distribution of one datum of a property. For each element it lists (elemId<i>)
// the value (elemValue<i>) that replaces the datum fieldName of the property propId, so one property can give each of
// its elements another thickness, density or section constant. The value an element gets is scaleFactor * elemValue<i>
// + valueOffset.
//
// Record: PropDistribution;id;type;propId;fieldName;locationNumber;scaleFactor;valueOffset;<entries: elemId;
//     elemValue>
// Four pairs make a line and a card goes on for as many lines as it has pairs; field 8 is a blank cell of the layout.
//
// ID is the number of the entry, unique among the PropDistribution cards only: it is for the convenience of the user
// and no Case Control command selects it. type is the card name of the property (BarProp, BeamProp, Beam3Prop,
// CompProp, CompPropGlobal, RodProp, ShearPanelProp, ShellProp, SolidProp or TubeProp) and propId names a property of
// that kind; fieldName is the name the format gives the datum ("Thickness", "ProductInertia12", ...). The format lists
// the names each kind of property supports: the card refuses any other. locationNumber picks the ply of a CompProp or
// CompPropGlobal or the station of a BeamProp or Beam3Prop for the data that vary over them; it has no default, so a
// blank one stays blank (a common deck gives the damping StructuralDamping of a CompPropGlobal with none). scaleFactor
// is 1.0 and valueOffset 0.0 when blank.
//
// A SolidProp has the one name MatFrameId, the material coordinate system of the element: its values are integers, at
// least -2 , and scaleFactor and valueOffset stay blank (the format says to leave them). Every other kind has real
// values. A value is kept as a real in both cases and written as an integer for a SolidProp.
//
// A card with no pair gives the elements nothing, so the property keeps its own value; the card is kept. An
// element is listed at most once in a card; that the same element is not given a value by another PropDistribution of
// the same propId and fieldName is a rule between cards that the card cannot see.
struct PropDistributionCard
{
    base::EntityId id = 0; // unique among the PropDistribution cards
    DistributedPropertyType type = DistributedPropertyType::ShellProp;
    base::EntityId propId = 0;
    std::string fieldName;                      // upper case: one of the names the format lists for the type
    std::optional<std::int32_t> locationNumber; // the ply or station, not negative
    double scaleFactor = 1.0;
    double valueOffset = 0.0;
    std::vector<std::pair<base::EntityId, double>> entries; // (elemId, elemValue)

    [[nodiscard]] bool operator==(const PropDistributionCard&) const noexcept = default;
};

} // namespace oor::model
