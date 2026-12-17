#pragma once

#include <cstdint>
#include <string>

namespace oor::model
{

// One UserDefined9Attributes card: the attributes of the user dummy element number 9, whose connection is a
// UserDefined9 card and whose property is a UserDefined9Prop card. The element routines that give the dummy element
// its stiffness and its output are written by the user; the UserDefined9Attributes card tells the solver how many
// fields the two cards have.
//
// Record: UserDefined9Attributes;nodeCount;connectionFieldCount;propertyFieldCount;displacementComponentCount;
//     elementName
//
//   nodeCount    the most grid points the element connects: a positive integer
//   connectionFieldCount    how many additional fields connectionFields<i> the UserDefined9 card has: zero or more
//   propertyFieldCount    how many additional fields propertyFields<j> the UserDefined9Prop card has: 0 to 24
//   displacementComponentCount    the displacement components per grid point of the differential stiffness matrix: 3 or
//         6, and 0 for an element with no differential stiffness
//   elementName  the name of the connection and of the property card; a common deck names the connection CrackTip2D and
//         says the property is CrackTip2DProp (the same name with a P in place of the C). A name is one to eight
//         characters, or blank (the cards keep the names UserDefined9 and UserDefined9Prop).
//
// The format of the UserDefined1Attributes to UserDefined9Attributes entry says the number i runs from 3 to 9
// and those of UserDefined1 to UserDefined9 and UserDefined1Prop to UserDefined9Prop from 3 to 7; the numbered dummy
// elements of the format are UserDefined1 to UserDefined9, so the library reads the nine numbers 1 to 9 for the three
// entries. The format adds that UserDefined9Attributes is used only by the CrackTip3D element, and
// UserDefined8Attributes only by CrackTip2D.
//
// The format gives no default for connectionFieldCount, propertyFieldCount and displacementComponentCount: a blank one
// is read as 0 (a value every one of them accepts) and the three are always written. elementName is a card name, so it
// is kept in upper case. The card has no ID (IdSpace::None) and names no other card: elementName is a word, not a
// reference. The format does not say a deck may have only one UserDefined9Attributes card, so the library keeps every
// one it reads and leaves the question of two of one number to the checks between cards.
struct UserDefined9AttributesCard
{
    std::int32_t nodeCount = 0;                  // nodeCount
    std::int32_t connectionFieldCount = 0;       // connectionFieldCount
    std::int32_t propertyFieldCount = 0;         // propertyFieldCount
    std::int32_t displacementComponentCount = 0; // displacementComponentCount
    std::string elementName;                     // elementName: the neutral name of the element card
};

} // namespace oor::model
