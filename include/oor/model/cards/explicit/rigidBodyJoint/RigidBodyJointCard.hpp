#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace oor::model
{

// The jointType of a RigidBodyJoint: which relative motion of the two rigid bodies the joint allows (format, in
// this order).
enum class RigidBodyJointType : std::uint8_t
{
    Spherical,    // SphericalJoint: two coincident nodes stay coincident
    Revolute,     // RevoluteJoint: two pairs of coincident nodes: rotation about the line through them
    Cylindrical,  // CylindricalJoint: a revolute joint that also slides along that line
    Planar,       // PlanarJoint: a revolute joint that also moves normal to the line
    Universal,    // UniversalJoint: two orthogonal axes about which the bodies rotate
    Translational // TranslationalJoint: a cylindrical joint with a third pair of nodes that stops the rotation
};
inline constexpr std::array<std::string_view, 6> RIGID_BODY_JOINT_TYPE_WORDS{
    "SphericalJoint", "RevoluteJoint", "CylindricalJoint", "PlanarJoint", "UniversalJoint", "TranslationalJoint"};

// How many of node1 to node6 a joint of this type has: two for a spherical joint, four for the types with two pairs of
// nodes and six for the translational one (format: node3 and node4 are defined for every type but SphericalJoint, node5
// and node6 for TranslationalJoint only).
[[nodiscard]] constexpr std::size_t rigidBodyJointNodeCount(RigidBodyJointType type) noexcept
{
    switch (type)
    {
    case RigidBodyJointType::Spherical:
        return 2;
    case RigidBodyJointType::Translational:
        return 6;
    case RigidBodyJointType::Revolute:
    case RigidBodyJointType::Cylindrical:
    case RigidBodyJointType::Planar:
    case RigidBodyJointType::Universal:
        break;
    }
    return 4;
}

// One RigidBodyJoint card (SOL 700): a joint between two rigid bodies. The nodes alternate between the bodies: node1,
// node3 and node5 are grid points of rigid body A and node2, node4 and node6 of rigid body B, and the type says which
// relative motions the pairs allow. The joint is enforced with a penalty whose stiffness is penaltyScale times a
// stiffness the solver chooses.
//
// Record: RigidBodyJoint;id;jointType;node1;node2;node3;node4;node5;node6;penaltyScale
// The penaltyScale of the format drawing is in the third cell of the second line, field 10. The format does not say
// that the ID shares a space with any other card, so it is unique among the RigidBodyJoint cards only (RigidJoint, the
// rigid joint element of the rigid family, is another card). The nodes are grid points; the format does not require
// them to be distinct.
struct RigidBodyJointCard
{
    base::EntityId id = 0;
    RigidBodyJointType type = RigidBodyJointType::Spherical;
    std::vector<base::EntityId> nodes; // rigidBodyJointNodeCount(type) grid points, in the order node1, node2, ...
    double penaltyScale = 1.0;         // relative penalty stiffness, not negative
};

} // namespace oor::model
