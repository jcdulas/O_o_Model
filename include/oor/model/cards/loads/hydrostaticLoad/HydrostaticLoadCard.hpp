#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One HydrostaticLoad card: a hydrostatic pressure load on the faces of shell and solid elements, from element and grid
// sets (the fluid has no cavity of its own: its density is on the card). The pressure at a face is
// nominalPressure plus density times gravity times the depth H below the free surface; the card becomes an equivalent
// set of FacePressureLoad entries with the same load set id.
//
// Record: HydrostaticLoad;id;nominalPressure;density;gravity;elementSetId;nodeSetId;punchPressureLoads;
//     overrideOption;frameOrNode;baseHeight;heightAbove;controlNodeSetId
// In this library's numbering (field 1 is id): nominalPressure is field 2, density 3, gravity 4, elementSetId 5,
// nodeSetId 6, punchPressureLoads 7, overrideOption 8, and the second line is frameId/GRD in field 9, baseHeight 10,
// heightAbove 11 and controlNodeSetId 12. The defaults are static, so a field that holds its default is written blank:
// nominalPressure 0.0, gravity 1.0, elementSetId, nodeSetId, punchPressureLoads, overrideOption, frameId/GRD and
// controlNodeSetId 0, baseHeight and heightAbove 0.0. density is required and above zero (the format gives it no
// default). nominalPressure and gravity may be negative (an external pressure changes their signs); punchPressureLoads
// and overrideOption are 0 or 1, as the format lists them.
//
// id is a load set ID shared with the other load cards (IdSpace::Group, category Load). elementSetId (elements of the
// interface) and nodeSetId (their grid points) name a TypedIdList or an IdList (ReferenceTarget::Set) and
// controlNodeSetId (the control grids that give the direction of the pressure on an open geometry) a TypedIdList of
// points; a zero is blank and names nothing. The format lets both elementSetId and nodeSetId be blank, and so does the
// card. frameId/GRD is one number whose sign is a switch (HydrostaticSupport.hpp): the card keeps it as written.
struct HydrostaticLoadCard
{
    base::EntityId id = 0;
    double nominalPressure = 0.0;
    double density = 0.0; // required, above zero
    double gravity = 1.0;
    base::EntityId elementSetId = 0;
    base::EntityId nodeSetId = 0;
    std::int32_t punchPressureLoads = 0;
    std::int32_t overrideOption = 0;
    base::EntityId frameOrNode = 0; // >= 0: a coordinate system (0 basic); < 0: minus the ID of a grid point
    double baseHeight = 0.0;
    double heightAbove = 0.0;
    base::EntityId controlNodeSetId = 0;

    [[nodiscard]] bool operator==(const HydrostaticLoadCard&) const noexcept = default;
};

} // namespace oor::model
