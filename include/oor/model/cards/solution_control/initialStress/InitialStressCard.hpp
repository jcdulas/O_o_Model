#pragma once

#include "oor/model/cards/solution_control/InitialStateRange.hpp"

#include <array>
#include <cstdint>
#include <optional>

namespace oor::model
{

// How many stress components an InitialStress has.
inline constexpr std::size_t INITIAL_STRESS_COMPONENTS = 7;

// One InitialStress card (SOL 400): an initial stress, for the elements, integration points and layers of a range. It
// acts in SOL 400 only, and the stresses must be self-equilibrating and must not produce material nonlinearity.
// The format gives the meaning of the components for each kind of element (normal and shear stresses, in the
// basic system x, y, z or in the element system 1, 2, 3), which depends on the element and is not checked.
//
// Record: InitialStress;firstElemId;lastElemId;firstPoint;lastPoint;firstLayer;lastLayer;stress1;stress2;stress3;
//     stress4;stress5;stress6;stress7;coordinate;frameId
// The six first fields are the range of `InitialStateRange`. Up to seven components are given and a blank one is 0.0.
// The third line has the word coordinate in its first field and frameId after it, and says in which system the
// components are evaluated: frameId = -1 the element system, frameId = 0 the basic system (the format allows only -1
// and 0 and gives no other number, so a coordinate system card is not named: frameId is not a reference, whatever the
// format's name for the field suggests). Without the line the system is the element's for a ShellQuad4 and a ShellTria3
// (the default of the format, which names these two elements only), and the format says nothing for the others. The
// card keeps the frameId when the coordinate line is given with one (`frameId`), and nothing when the line is not there
// or its frameId is blank.
struct InitialStressCard
{
    InitialStateRange range;
    std::array<double, INITIAL_STRESS_COMPONENTS> stress{}; // stress1 to stress7, 0.0 when blank
    std::optional<std::int32_t> frameId;                    // -1 or 0 when the coordinate line is given

    [[nodiscard]] bool operator==(const InitialStressCard&) const noexcept = default;
};

} // namespace oor::model
