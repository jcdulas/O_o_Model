#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// The enforced deformation of one element of an AxialDeformationLoad card.
struct ElementDeformation
{
    base::EntityId element = 0; // elemId<i>: a Rod2, Rod2InlineSection, Tube2, Bar2 or Beam2
    double deformation = 0.0;   // the enforced deformation: a positive value is an elongation

    [[nodiscard]] bool operator==(const ElementDeformation&) const noexcept = default;
};

// One AxialDeformationLoad card: enforced axial deformations of one-dimensional elements, for static analysis.
//
// Record: AxialDeformationLoad;id;<deformations: elemId;deformation>
// One to three deformations per card; a card with two or three of them is still one card here, written
// back as it was read. The set is selected by the Case Control command DeformationLoadSelection.
struct AxialDeformationLoadCard
{
    static constexpr std::size_t MAX_DEFORMATIONS = 3;

    base::EntityId id = 0;
    std::vector<ElementDeformation> deformations;
};

} // namespace oor::model
