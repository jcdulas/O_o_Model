#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>
#include <string>

namespace oor::model
{

// One HeatSurfacePointOrLine card: a boundary condition surface element defined by grid points and a HeatSurfaceProp
// property.
//
// Record: HeatSurfacePointOrLine;id;propId;kind;frontViewId;backViewId;node1;node2;orientationNode;
//     frontRadiationPropId;backRadiationPropId;midsideNode;directionFrameId;direction1;direction2;direction3
// kind is GeomPoint (node1 only), Line, EllipticCylinder, ForcedConvectionTube or Tube (node1 and node2).
// orientationNode is the orientation grid point, directionFrameId the system of the orientation vector direction1,
// direction2, direction3 (whose origin is node1), midsideNode the mid-side point of a Line. A blank ViewFactorFace or
// RadiationProp number, orientationNode, midsideNode and directionFrameId are 0 (the format lets HeatSurfaceDefaults
// give defaults; HeatSurfaceDefaults is not typed). propId is the ID of a HeatSurfaceProp, not a structural property.
struct HeatSurfacePointOrLineCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::string kind = "Line";
    base::EntityId frontViewId = 0;
    base::EntityId backViewId = 0;
    base::EntityId node1 = 0;
    base::EntityId node2 = 0; // 0 for a GeomPoint
    base::EntityId orientationNode = 0;
    base::EntityId frontRadiationPropId = 0;
    base::EntityId backRadiationPropId = 0;
    base::EntityId midsideNode = 0;
    base::EntityId directionFrameId = 0;
    std::optional<double> direction1;
    std::optional<double> direction2;
    std::optional<double> direction3;
};

} // namespace oor::model
