#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string>

namespace oor::model
{

// One CrossSpectrumPair card: a pair of response quantities for the cross-power spectral density and the
// cross-correlation functions of a random analysis (selected by CrossSpectrumPair in Case Control; several cards may
// share an id).
//
// Record: CrossSpectrumPair;id;responseKind1;targetId1;component1;responseKind2;targetId2;component2;curveId
// responseKind<i> is the kind of response (displacement, velocity, acceleration, applied load, constraint force,
// stress, strain, element force), targetId<i> the element (Stress, Strain, ElemForce) or the grid or scalar
// point, component<i> the item code, curveId the optional curve ID. A blank responseKind is the other one, stored
// resolved. The words are kept as written, in upper case.
struct CrossSpectrumPairCard
{
    base::EntityId id = 0;
    std::array<std::string, 2> responseKinds;
    std::array<base::EntityId, 2> targetIds{0, 0};
    std::array<std::int32_t, 2> components{0, 0};
    base::EntityId curveId = 0; // 0 is blank

    // True when the response i is an element response (its ID is an element).
    [[nodiscard]] bool isElementResponse(std::size_t index) const noexcept
    {
        const std::string& type = responseKinds[index];
        return type == "Stress" || type == "Strain" || type == "Force";
    }
};

} // namespace oor::model
