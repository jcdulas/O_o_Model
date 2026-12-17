#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/elements/DummyFieldList.hpp"

namespace oor::model
{

// One UserDefined4Prop card: the property of the user dummy elements of number 4 (the UserDefined4 cards name it in
// their id). The element routines that use it are written by the user; the UserDefined4Attributes card says how many
// additional fields it has.
//
// Record: UserDefined4Prop;id;matId;<propertyFields: propertyField>
//
//   id  the property ID: a positive integer, in the space of all the properties
//   matId  the material ID: a positive integer, a material of the model
//   propertyFields<j>   the additional fields, up to 24 (the propertyFieldCount of the UserDefined4Attributes card,
//        which is at most 24): integers or reals, which the user's routines define and check. The list keeps them in
//        the positions of the card, a blank included (a blank propertyFields<j> keeps its place, so the fields after it
//        keep their numbers).
//
// The format of UserDefined1Prop to UserDefined9Prop says the number i runs from 3 to 7; the library reads 1
// to 9 (see UserDefined4AttributesCard).
struct UserDefined4PropCard
{
    static constexpr std::size_t MOST_ADDITIONAL_FIELDS = 24;

    base::EntityId id = 0;
    base::EntityId matId = 0;
    DummyFieldList fields; // A1, A2, ...: integer, real or blank; never ends with a blank
};

} // namespace oor::model
