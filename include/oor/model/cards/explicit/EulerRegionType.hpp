#pragma once

#include "oor/model/references/ReferenceVisitor.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The kind of region of an Eulerian mesh that a region card describes (the shapeType field of an EulerForceRegion, and
// of the InitialConditionRegion that gives initial conditions in the same way): the region is a closed surface, a
// sphere, a cylinder, a box or a list of elements. The enumerators are numbered in the order of EULER_REGION_WORDS. The
// words are those of the format: the sphere is Sphere and the cylinder is Cylinder, while the cards that define them
// are SphereShape and CylinderShape.
enum class EulerRegionType : std::uint8_t
{
    Surface,  // Surface: inside or outside a closed multifaceted surface (an InitialSurfaceVolume)
    Sphere,   // Sphere: inside a sphere (a SphereShape card)
    Cylinder, // Cylinder: inside a cylinder (a CylinderShape card)
    Box,      // Box: inside a box (a ContactBoxRegion card)
    Element   // Elements: a list of Euler elements (an IdList)
};

inline constexpr std::array<std::string_view, 5> EULER_REGION_WORDS{"Surface", "Sphere", "Cylinder", "Box", "Elements"};

// What the id of a region of this type names. The shapes InitialSurfaceVolume, SphereShape and CylinderShape are in
// one category; the box is a ContactBoxRegion, which the library keeps with the contact surfaces; a list of elements is
// an IdList (a set).
[[nodiscard]] constexpr ReferenceTarget regionShapeTarget(EulerRegionType type) noexcept
{
    switch (type)
    {
    case EulerRegionType::Surface:
    case EulerRegionType::Sphere:
    case EulerRegionType::Cylinder:
        return ReferenceTarget::EulerRegionShape;
    case EulerRegionType::Box:
        return ReferenceTarget::ContactSurface;
    case EulerRegionType::Element:
        return ReferenceTarget::Set;
    }
    return ReferenceTarget::Other;
}

} // namespace oor::model
