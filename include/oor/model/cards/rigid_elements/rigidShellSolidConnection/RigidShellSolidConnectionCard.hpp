#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// kind: what the IDs of a RigidShellSolidConnection are, elements or grid points.
enum class RigidShellSolidConnectionType : std::uint8_t
{
    Element, // Elements (the default)
    Grid     // Node
};

inline constexpr std::array<std::string_view, 2> RIGID_SHELL_SOLID_CONNECTION_TYPE_WORDS{"Elements", "Node"};

// One RigidShellSolidConnection card: a clamped connection between a shell and a solid element (multipoint
// constraints).
//
// Record: RigidShellSolidConnection;id;kind;shellId1;solidIdA1;solidIdB1;shellId2;solidIdA2;solidIdB2
// With kind = Elements (the default when blank) the connection is described by two elements: shellId1 is the shell
// element and solidIdA1 the solid element, the other fields are blank. With kind = Node it is described by grid points:
// shellId1 is a shell grid point, solidIdA1 and solidIdB1 solid grid points (solidIdB1 may be blank), and the second
// group shellId2, solidIdA2, solidIdB2 is optional (blank or positive). The ids are kept in the order of the card:
// shellId1, solidIdA1, solidIdB1, shellId2, solidIdA2, solidIdB2 (0 for a blank field). The form kind = INTC of another
// input dialect is refused. The rigid elements share the ID space of the elements.
struct RigidShellSolidConnectionCard
{
    static constexpr std::size_t ID_COUNT = 6;

    base::EntityId id = 0;
    RigidShellSolidConnectionType kind = RigidShellSolidConnectionType::Element;
    std::array<base::EntityId, ID_COUNT> ids{0, 0, 0, 0, 0, 0};
};

} // namespace oor::model
