#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

namespace oor::model
{

// How a CosimulationArea describes the coupled area: by the faces of elements, by grid points or by elements.
enum class CosimulationAreaType : std::uint8_t
{
    Surface,
    Point,
    Volume,
};

// The words of kind, in the order of the enumeration.
inline constexpr std::array<std::string_view, 3> COSIMULATION_AREA_WORDS{"Surface", "Point", "Volume"};

// One face of the Surface form: an element and the number of its face, the numbering of the sides of a HeatSurfaceSide.
struct CosimulationFace
{
    base::EntityId elemId = 0;
    std::int32_t face = 0;

    [[nodiscard]] bool operator==(const CosimulationFace&) const noexcept = default;
};

// One CosimulationArea card (SOL 400): the coupled area through which the solver exchanges data with a co-simulation
// partner. A CosimulationService names it twice, as the area that receives the partner's input and the one that gives
// the output.
//
// Record:
//   CosimulationArea;id;kind;<nodes: nodeIds>
//   CosimulationArea;id;kind;<elements: elemIds>
//   CosimulationArea;id;kind;<faces: elemIds;faceIds>
// kind is Surface when blank. Each form lists its items over as many continuation lines as it needs, with no end
// marker; a blank field is the padding of a line. The first line holds nothing but id and kind, as the layout has
// it, so a value in fields 3 to 8 is refused.
//
// The format does not draw Through. The step brief asked for it, and a list of grid points or elements is the usual
// place for it, so the GeomPoint and Volume lists accept "a Through b" (upwards, no By), kept as written like every
// list of IDs of the library; the Surface pairs have none. A line holds eight values: a ninth one would sit in the
// field that a fixed deck keeps for the continuation marker, so the card reads eight to a line, as the layout has it.
//
// The card is one of the three forms: `faces` for Surface, `runs` for GeomPoint (grid points) and Volume (elements),
// and the other list is empty. The id is unique among the CosimulationArea cards (IdSpace::PerCardType, category
// CosimulationGroup).
struct CosimulationAreaCard
{
    base::EntityId id = 0;
    CosimulationAreaType kind = CosimulationAreaType::Surface;
    std::vector<CosimulationFace> faces; // Surface
    std::vector<ContactRun> runs;        // GeomPoint and Volume
};

} // namespace oor::model
