#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <string_view>

namespace oor::model
{

// One SolidProp card: the property of solid elements (SolidHexa, SolidPenta, SolidTetra).
//
// Record: SolidProp;id;matId;matFrameId;integration;stressLocation;integrationOrder;elementFunction
//
// integration, stressLocation and integrationOrder take an integer or a word on the card; they are kept as the word (0
// is BubbleFunctions, 2 is TwoPoints, ...) and an empty text is a blank, whose meaning depends on the element type and
// so is not resolved. matFrameId is the material coordinate system: 0 the basic system, -1 the element system, -2 the
// standard element system.
struct SolidPropCard
{
    static constexpr std::string_view DEFAULT_ELEMENT_FUNCTION = "SolidMechanics";

    base::EntityId id = 0;
    base::EntityId matId = 0;
    base::EntityId matFrameId = 0;
    std::string integration;      // integration: BubbleFunctions, Gauss, TwoPoints or ThreePoints; empty for blank
    std::string stressLocation;   // stressLocation: the grid points or the Gauss points; empty for blank
    std::string integrationOrder; // integrationOrder: Reduced or Full; empty for blank
    std::string elementFunction{
        DEFAULT_ELEMENT_FUNCTION}; // SolidMechanics, PressureFluid, FreeFluid, Poroelastic or SolidShell
};

} // namespace oor::model
