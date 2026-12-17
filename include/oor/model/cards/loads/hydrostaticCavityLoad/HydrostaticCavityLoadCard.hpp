#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One HydrostaticCavityLoad card: a hydrostatic pressure load on the faces of shell and solid elements that are wetted
// by a fluid cavity. The cavity is a SolidProp (its FluidMat gives the density), the pressure at a wetted face is
// nominalPressure plus the density times gravity times the depth below the free surface, and punchPressureLoads asks
// for the resulting FacePressureLoad entries to be punched (the format says the card is not supported by SOL 101, which
// has no fluid-structure interface).
//
// Record: HydrostaticCavityLoad;id;propId;nominalPressure;gravity;punchOption;punchPressureLoads;overrideOption;
//     frameOrNode;baseHeight;heightAbove
// In this library's numbering (field 1 is id): propId is field 2, nominalPressure 3, gravity 4, punchOption 5,
// punchPressureLoads 6, overrideOption 7, field 8 is blank, and the second line is frameId/GRD in field 9, baseHeight
// 10 and heightAbove 11. The defaults are static, so a field that holds its default is written blank: nominalPressure
// 0.0, gravity 1.0, punchOption, punchPressureLoads and overrideOption 0, frameId/GRD 0 (the basic system), baseHeight
// and heightAbove 0.0. punchOption is 0 to 3 (nothing, the grids, the elements, both: what is punched) and
// punchPressureLoads and overrideOption are 0 or 1, as the format lists them. nominalPressure and gravity may be
// negative (an external pressure: the format says to change the signs).
//
// id is a load set ID shared with the other load cards (IdSpace::Group, category Load: Case Control
// StaticLoadSelection selects it). propId is the ID of a property (ReferenceTarget::Property): the format says a
// SolidProp and the library does not tell the kinds of property apart, so a card that names a CompProp is not refused
// here. frameId/GRD is one number whose sign is a switch (HydrostaticSupport.hpp): the card keeps it as written, and it
// names a coordinate system when it is above zero and a grid point when it is below.
struct HydrostaticCavityLoadCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    double nominalPressure = 0.0;
    double gravity = 1.0;
    std::int32_t punchOption = 0;
    std::int32_t punchPressureLoads = 0;
    std::int32_t overrideOption = 0;
    base::EntityId frameOrNode = 0; // >= 0: a coordinate system (0 basic); < 0: minus the ID of a grid point
    double baseHeight = 0.0;
    double heightAbove = 0.0;

    [[nodiscard]] bool operator==(const HydrostaticCavityLoadCard&) const noexcept = default;
};

} // namespace oor::model
