#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/ExplicitKeywords.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace oor::model
{

// The propertyKind<i> of a PorousFlowBoundary: the property of the flow boundary that the propertyValue<i> next to it
// gives. The words are those of the format, in its order.
enum class PorousFlowProperty : std::uint8_t
{
    Material,       // Material: the EulerMat of the material that flows in (an integer)
    XVelocity,      // VelocityX
    YVelocity,      // VelocityY
    ZVelocity,      // VelocityZ
    Pressure,       // PressureQuantity
    Density,        // Density
    SpecificEnergy, // SpecificInternalEnergy: the specific internal energy
    Flow,           // EulerFlowBoundary: In, Out or Both (a word)
    Method          // Method: how the material is transported, VelocityQuantity or PressureQuantity (a word)
};
inline constexpr std::array<std::string_view, 9> POROUS_FLOW_PROPERTY_WORDS{
    "Material",      "VelocityX", "VelocityY", "VelocityZ", "PressureQuantity", "Density", "SpecificInternalEnergy",
    "FlowDirection", "Method"};

// The propertyValue<i> of a propertyKind<i> of Method: the method of material transport through the porous
// (sub)surface.
enum class PorousFlowMethod : std::uint8_t
{
    Velocity,
    Pressure
};
inline constexpr std::array<std::string_view, 2> POROUS_FLOW_METHOD_WORDS{"VelocityQuantity", "PressureQuantity"};

// A property is given once, so a card has at most one pair for each of the nine words; the names of the pairs are fixed
// here so that a message and a reference can name the pair without building a string.
inline constexpr std::size_t POROUS_FLOW_MAX_ENTRIES = POROUS_FLOW_PROPERTY_WORDS.size();
inline constexpr std::array<const char*, POROUS_FLOW_MAX_ENTRIES> POROUS_FLOW_KIND_NAMES{
    "propertyKind1", "propertyKind2", "propertyKind3", "propertyKind4", "propertyKind5",
    "propertyKind6", "propertyKind7", "propertyKind8", "propertyKind9"};
inline constexpr std::array<const char*, POROUS_FLOW_MAX_ENTRIES> POROUS_FLOW_VALUE_NAMES{
    "propertyValue1", "propertyValue2", "propertyValue3", "propertyValue4", "propertyValue5",
    "propertyValue6", "propertyValue7", "propertyValue8", "propertyValue9"};
inline constexpr std::array<const char*, POROUS_FLOW_MAX_ENTRIES> POROUS_FLOW_VALUE_REFERENCES{
    "propertyValue1", "propertyValue2", "propertyValue3", "propertyValue4", "propertyValue5",
    "propertyValue6", "propertyValue7", "propertyValue8", "propertyValue9"};

// One propertyKind<i> and propertyValue<i> of a PorousFlowBoundary. Only the member that the property uses means
// anything; the others keep their defaults, so that two entries with the same meaning compare the same.
struct PorousFlowBoundaryEntry
{
    PorousFlowProperty property = PorousFlowProperty::XVelocity;
    double number = 0.0; // VelocityX, VelocityY, VelocityZ, PressureQuantity, Density and SpecificInternalEnergy
    base::EntityId material = 0;                          // Material
    FlowDirection flow = FlowDirection::Both;             // EulerFlowBoundary
    PorousFlowMethod method = PorousFlowMethod::Velocity; // Method

    [[nodiscard]] bool operator==(const PorousFlowBoundaryEntry&) const noexcept = default;
};

// One PorousFlowBoundary card (SOL 700): the properties of a flow of material through a porous part of a coupling
// surface (a constant flow boundary): the velocity, pressure, density and energy of what flows, the material and the
// kind of boundary. A GasBagLeakage of porosityKind PorousFlowBoundary names it, and the open area is the area of the
// surface times the GasBagLeakage coefficient. Properties that the card does not give are those of the Euler element
// that the surface cuts.
//
// Record: PorousFlowBoundary;id;<properties: propertyKind;propertyValue>
// The pairs go on without a gap over the continuation lines, propertyKind<i> in field 2i+1 and propertyValue<i> in
// field 2i+2; field 2 is an empty cell. The propertyValue is read by the propertyKind: an integer for Material, a real
// for the six physical quantities, and a word for EulerFlowBoundary (In, Out or Both, Both when blank) and for Method
// (VelocityQuantity or PressureQuantity, VelocityQuantity when blank). The format marks the value required but also
// gives a default for the two words, and the card follows the defaults. At least one pair is needed, and a property
// comes once (the format does not say it, but a repeat would contradict itself). A pair that is blank in both fields is
// skipped. The cards are written back with the pairs in the order they were given and without gaps.
struct PorousFlowBoundaryCard
{
    base::EntityId id = 0; // unique among the PorousFlowBoundary cards
    std::vector<PorousFlowBoundaryEntry> entries;
};

} // namespace oor::model
