#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

// One NonlinearUserOutput card: the user defined output of the explicit nonlinear analysis of SOL 700 (the user
// subroutine is attached with ServiceConnection in the File Management Section).
//
// Record: NonlinearUserOutput;id;groupName;outputKind;timeInterval;stepInterval;outputName;<entities: entityId>
// The IDs on the continuation lines are element IDs with outputKind = ElemExplicitOutput and grid point IDs with
// outputKind = NodeExplicitOutput. At most one of timeInterval and stepInterval is given.
struct NonlinearUserOutputCard
{
    base::EntityId id = 0; // id: the unique output number
    std::string groupName; // groupName: the name of the group of the ServiceConnection statement
    std::string outputKind = "ElemExplicitOutput"; // outputKind: ElemExplicitOutput (elements) or NodeExplicitOutput
                                                   // (Lagrangian grid points)
    std::optional<double> timeInterval;       // timeInterval: the output time interval; blank when stepInterval is used
    std::optional<std::int32_t> stepInterval; // stepInterval: the output step interval; blank when timeInterval is used
    std::string outputName;                // outputName: the name of the output request (the output file names have it)
    std::vector<base::EntityId> entityIds; // the elements or grid points of the output
};

} // namespace oor::model
