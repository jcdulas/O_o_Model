#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <string>

namespace oor::model
{

// How many fields the card keeps after gridFieldId without reading them: fields 5 to 12, eight of them.
inline constexpr std::size_t ELEM_GENERATION_OPTION_COUNT = 8;

// One ElemGeneration card: the generation of elements in a field of grid points (the geometry-based mesh generation
// cards of the format, with nodeG and EGRID). It makes elements, it is not an element, and the library does not expand
// it.
//
// Record: ElemGeneration;kind;firstElemId;propId;gridFieldId;direction;thicknessOption;lowElemId;highElemId;valueA;
//     valueB;valueC;valueD
//
// kind is the element type to generate (Tria3, Tria6, Quad4, Quad8, Hexa8, Hexa20, ...; no list is known here, so any
// name is kept), firstElemId the first element ID of the elements the card makes, propId their property and gridFieldId
// the nodeG field they are generated in (a plain ID: nodeG is not typed). The card is not in the format list and the
// format says no more.
//
// What is not known is kept as the deck wrote it. The fields after gridFieldId are `options`, in the order of the
// layout (direction, thicknessOption, lowElemId, highElemId, then valueA to valueD of the second line), each the text
// of its field in upper case, empty when the field is blank. A deck may put an integer in direction (ElemGeneration
// Quad4 110001 2 1 1), so the types of those fields are not settled and the card does not decide them. A field after
// the twelfth is refused.
struct ElemGenerationCard
{
    std::string kind; // upper case, never blank
    base::EntityId firstElemId = 0;
    base::EntityId propId = 0;
    base::EntityId gridFieldId = 0;
    std::array<std::string, ELEM_GENERATION_OPTION_COUNT> options;

    [[nodiscard]] bool operator==(const ElemGenerationCard&) const noexcept = default;
};

} // namespace oor::model
