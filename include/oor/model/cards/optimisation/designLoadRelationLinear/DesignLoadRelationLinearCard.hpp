#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/optimisation/DesignTerms.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

// One DesignLoadRelationLinear card: a value of a load as a linear function of design variables (SOL 200 with
// AnalysisKind = STATICS).
//
// Record: DesignLoadRelationLinear;id;kind;setId;fieldName;minValue;maxValue;constant0;attribute1;attribute2;
//     attribute3;attribute4;attribute5;<terms: designVarId;coefficient>
//   load value = constant0 + sum of coefficients<i> * (design variable designVarIds<i>)
//
// kind is the name of the load card (PointForceLoad, LoadCombination or PointMomentLoad: the format lists these three),
// setId the set of loads that holds it and fieldName the name of the value on that card: magnitude, directionX,
// directionY or directionZ of a PointForceLoad, mass, directionX, directionY or directionZ of a PointMomentLoad,
// scaleFactor or scaleFactor<i> of a LoadCombination (the scale factor, or the factor of the i-th load set). The
// attributes<i> tell which load of the set is meant: of a PointForceLoad or a PointMomentLoad, attribute1 is the grid
// point and attribute2 the coordinate system; of a LoadCombination, attribute1 is 0 when fieldName is scaleFactor and
// the load set loadSetId<i> otherwise. They are optional (left out, the load that qualifies with the others is the
// one), so a blank is kept blank (`std::nullopt`) apart from a 0, which a LoadCombination with fieldName scaleFactor
// asks for. minValue, the lowest value the load may take, is -1.0E35 and maxValue 1.0E20 when blank, and constant0 0.0:
// defaults that do not depend on another field, stored as they are and written as blanks (the format applies the limits
// only when the load is not a function of one variable and constant0 = 0, a matter of the design model). The first
// coefficient may be the word PropertyValue, which takes it from the value the load has in the deck (only one
// coefficient may be PropertyValue, the first). fieldName is checked against the format's table for the three types,
// and kept as written for another kind. The ID is unique among the DesignLoadRelationLinear cards.
struct DesignLoadRelationLinearCard
{
    static constexpr double NO_LOWER_LIMIT = -1.0e35;
    static constexpr double NO_UPPER_LIMIT = 1.0e20;
    static constexpr std::size_t ATTRIBUTE_COUNT = 5;

    base::EntityId id = 0;
    std::string kind; // the neutral name of the load card type ("PointForceLoad"), or the word in upper case
    base::EntityId setId = 0;
    std::string fieldName; // upper case
    double minValue = NO_LOWER_LIMIT;
    double maxValue = NO_UPPER_LIMIT;
    double constant0 = 0.0;
    std::array<std::optional<std::int32_t>, ATTRIBUTE_COUNT> attributes;
    std::vector<DesignTerm> terms; // at least one; the first coefficient is PropertyValue when `fromProperty`
    bool fromProperty = false;

    [[nodiscard]] bool operator==(const DesignLoadRelationLinearCard&) const noexcept = default;
};

// What an attribute of a DesignLoadRelationLinear names, by the table of the format.
enum class LoadAttribute : std::uint8_t
{
    Unused,            // the attribute means nothing for this load (or the kind is none of the three)
    Grid,              // a grid point: attribute1 of a PointForceLoad and a PointMomentLoad
    Coordinate,        // a coordinate system: attribute2 of a PointForceLoad and a PointMomentLoad
    LoadCombinationSet // a set of loads: attribute1 of a LoadCombination whose fieldName is scaleFactor<i> (not
                       // scaleFactor: then it is 0)
};

// What the attribute number `index` (0 is attribute1) of the card names.
[[nodiscard]] LoadAttribute loadAttributeOf(const DesignLoadRelationLinearCard& card, std::size_t index);

} // namespace oor::model
