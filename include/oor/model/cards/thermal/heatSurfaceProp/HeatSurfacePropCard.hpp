#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// One HeatSurfaceProp card: the property of a HeatSurfacePointOrLine surface element.
//
// Record: HeatSurfaceProp;id;area;diameter1;diameter2
// area is the area (GeomPoint), the effective width (LINE, EllipticCylinder), the wall thickness (an inner Tube);
// diameter1 and diameter2 are the diameters of EllipticCylinder, Tube and ForcedConvectionTube surfaces. All three may
// be blank: absent values are `std::nullopt`. A blank diameter2 is diameter1 (format), stored resolved and always
// written once diameter1 is there.
struct HeatSurfacePropCard
{
    base::EntityId id = 0;
    std::optional<double> area;
    std::optional<double> diameter1;
    std::optional<double> diameter2;
};

} // namespace oor::model
