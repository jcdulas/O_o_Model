#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/optimisation/DesignField.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

// The DesignVarLink line of a DesignTopometryRegion: the thickness of a ply as a linear function of the thickness of a
// ply of another DesignTopometryRegion (the DesignTopometryRegion `tableId`, of the same propId): this variable =
// constant0 + coefficient1 * (that one).
struct DesignTopometryRegionLink
{
    base::EntityId tableId = 0; // the DesignTopometryRegion it follows
    double constant0 = 0.0;
    double coefficient1 = 0.0;

    [[nodiscard]] bool operator==(const DesignTopometryRegionLink&) const noexcept = default;
};

// The Symmetry line of a DesignTopometryRegion: the planes of mirror symmetry (mirrorPlane1 to mirrorPlane3: PlaneXy,
// PlaneYz or PlaneZx), the axis of cyclic symmetry (cyclicAxis: XDirection, YDirection or ZDirection) with its number
// of segments in 360 degrees (cyclicSegments), all in the coordinate system frameId, and the other properties that are
// symmetric to the propId (symmetryPropId<n>, which go on over the lines after the first).
struct DesignTopometryRegionSymmetry
{
    base::EntityId frameId = 0;              // blank: 0, the basic system
    std::array<std::string, 3> mirrorPlanes; // mirrorPlane1, mirrorPlane2, mirrorPlane3; empty when blank
    std::string cyclicAxis;                  // cyclicAxis; empty when blank
    std::int32_t cyclicSegments = 0;         // cyclicSegments; 0 when blank
    std::vector<base::EntityId> symmetricProperties;

    [[nodiscard]] bool operator==(const DesignTopometryRegionSymmetry&) const noexcept = default;
};

// One DesignTopometryRegion card: a design region of a topometry optimisation, in which the thickness or another
// property value of every element of one property is a design variable of its own.
//
// Record: DesignTopometryRegion;id;kind;propId;fieldName;initialValue;lowerBound;upperBound;designVarMoveLimit;
//     <keyed sections>
//   DesignVarLink;tableId;constant0;coefficient1
//   DesignDiscreteValues;discreteValuesId
//   Stress;stressLimit
//   Symmetry;frameId;mirrorPlane1;mirrorPlane2;mirrorPlane3;cyclicAxis;cyclicSegments;firstSymmetryPropId
//   (blank key);<symmetryProps: symmetryPropId>
// kind is the property card (BarProp, ShellProp, SolidProp, CompProp, ...), propId the property, which no other
// DesignTopometryRegion, DesignTopologyRegion or DesignPropRelationLinear or DesignPropRelationEquation may name. The
// target field is an exact neutral descriptor, such as "thickness"; numeric source-slot selectors are not accepted.
// initialValue, the initial value, has no default (it may be the value the model has: the card does not know it). A
// blank lowerBound is 0.5 times initialValue and a blank upperBound 1.5 times initialValue, defaults that depend on
// another field: they are stored resolved when initialValue is given (`resolveDefaultBounds`) and always written, and
// stay blank when initialValue is blank. designVarMoveLimit is 0.5 when blank, a default that does not depend on
// another field: stored as it is and written as a blank. The lines are read in any order and written in the order
// DesignVarLink, DesignDiscreteValues, Stress, Symmetry. What the format asks of a line (DesignVarLink only for kind
// CompProp, Stress only for ShellProp and thickness, Symmetry only for ShellProp and SolidProp) is not checked by the
// card.
struct DesignTopometryRegionCard
{
    static constexpr double DEFAULT_MOVE_LIMIT = 0.5;

    base::EntityId id = 0; // unique among the DesignTopometryRegion cards
    std::string kind;      // the neutral name of the property card type ("ShellProp"), or the word in upper case
    base::EntityId propId = 0;
    DesignField field;
    std::optional<double> initialValue;
    std::optional<double> lowerBound;
    std::optional<double> upperBound;
    double designVarMoveLimit = DEFAULT_MOVE_LIMIT;
    std::optional<DesignTopometryRegionLink> link;
    base::EntityId discreteValuesId =
        // the DesignDiscreteValues line: the DesignDiscreteValues of the discrete values; 0 when the card has no such
        // line
        0;
    std::optional<double> stressLimit; // stressLimit of the Stress line
    std::optional<DesignTopometryRegionSymmetry> symmetry;

    // Gives a blank lowerBound and upperBound the values the format says: 0.5 and 1.5 times initialValue. Nothing
    // changes without an initialValue.
    void resolveDefaultBounds() noexcept
    {
        if (!initialValue)
            return;
        if (!lowerBound)
            lowerBound = 0.5 * *initialValue;
        if (!upperBound)
            upperBound = 1.5 * *initialValue;
    }

    [[nodiscard]] bool operator==(const DesignTopometryRegionCard&) const noexcept = default;
};

} // namespace oor::model
