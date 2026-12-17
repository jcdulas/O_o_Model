#pragma once

#include "oor/base/math/Vec3.hpp"
#include "oor/model/design/DesignModel.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace oor::model
{

// What `applyDesign` does with the value a relation gives when it is outside the limits of the relation (minValue and
// maxValue of the card, or the default minValue of its field): the optimiser keeps the field within them, so the
// default clips; `Error` refuses the whole design point and names the relation; `Ignore` writes the value as the
// relation gives it.
enum class DesignLimitMode : std::uint8_t
{
    Clip,
    Error,
    Ignore,
};

struct DesignApplyOptions
{
    DesignLimitMode limits = DesignLimitMode::Clip;
    // A relation that cannot be applied (a card type or a field the library cannot write, a missing target) is left out
    // and reported, instead of refusing the whole design point.
    bool skipUnapplicable = false;
    // Also gives the DesignVar cards the values as their initial value (initialValue), the dependent ones included, so
    // that the deck written afterwards starts from the design point: its relations give, at its initial values, the
    // fields it holds. Without it the fields are at the design point and the initial values are not.
    bool setInitialValues = false;
};

// What happened to one field a relation drives.
struct DesignFieldChange
{
    std::size_t relation = 0; // the index in DesignModel::relations()
    double before = 0.0;      // the field in the model
    double requested = 0.0;   // what the relation gave
    double after = 0.0;       // what the model holds now (the limit when the value was clipped)
    DesignLimitHit limit = DesignLimitHit::None;
    bool changed = false; // false when the field holds the value to rounding (it was not written)
    // True when the card of the relation was changed too: its first coefficient was the word PropertyValue and is now
    // `before`, the value the field held (see applyDesign).
    bool coefficientFrozen = false;
};

// A grid point that the DesignNodeMove cards move.
struct DesignGridMove
{
    base::EntityId grid = 0;
    std::uint32_t row = 0; // in the Node table
    base::Vec3 before;     // X1 X2 X3 in the positionFrameId system of the grid point
    base::Vec3 after;
    base::Vec3 displacement; // the move, in the basic system
};

// What the DesignNodeMove cards do at a design point, worked out by analysis::DesignShapeChange: the grid points that
// move, the design variables whose initial value (initialValue) becomes the value of the point (the DesignNodeMove
// cards move a grid point by the change of its variable from initialValue, so the position of a grid point and the
// initialValue of the variables that move it stay a pair: applying a point twice moves the points once), and the
// DesignNodeMove cards left out (`skipUnapplicable`).
struct DesignShapeUpdate
{
    std::vector<DesignGridMove> moves;
    std::vector<std::size_t> variables; // indexes into DesignModel::variables()
    std::vector<std::size_t> skipped;   // indexes into DesignModel::shapeTerms()
    std::vector<std::string> problems;  // why each skipped card cannot be applied, in the same order
};

struct DesignUpdate
{
    std::vector<double> variables; // the values of the variables the point gave, the dependent ones from DesignVarLink
    std::vector<std::int8_t> variableBounds; // -1 under the lower bound, 0 within, 1 over the upper bound
    std::vector<DesignFieldChange> fields;   // every relation applied, in the order of the relations
    std::vector<std::size_t> skipped;        // the relations left out (skipUnapplicable): their index
    std::size_t changedFields = 0;
    std::vector<DesignGridMove> grids;      // the grid points moved, in the order of the Node table
    std::vector<std::size_t> skippedShapes; // the DesignNodeMove cards left out (skipUnapplicable): their index
    std::vector<std::string> shapeProblems; // why, aligned with skippedShapes
};

// Applies a design point to the model: evaluates DesignVarLink first (the dependent variables), then every relation,
// and writes the property, material and element fields they give, and the grid point moves of `shape`, all in one
// operation. The design was read from this model and the model has not changed since (DesignError otherwise).
// Everything that can fail is decided before the first write, and a failure while writing puts the model back as it
// was. A field whose new value equals the old one to rounding is not written, so a design point that reproduces the
// model leaves it, and its content version, as they were.
//
// A linear relation whose first coefficient is the word PropertyValue takes it from the value its field holds. When
// the design point changes that field, the card of the relation receives the value the field held as a number in
// place of the word (`coefficientFrozen` in the report): the relation stays the function it was, so the model gives
// the same fields when its design is read and evaluated again at the same point, and applying the point a second time
// changes nothing. The word stays on a relation whose field is not written.
//
// Two relations that drive the same field of the same card are an error. DesignShapeBasis, DesignBoundaryShape and
// DesignTopologyRegion are not applied (DesignModel::notApplied); the DesignNodeMove cards are applied when `shape`
// gives their moves (analysis::DesignApplication).
[[nodiscard]] DesignUpdate applyDesign(Model& model, const DesignModel& design, const DesignPoint& point,
                                       const DesignApplyOptions& options = {}, const DesignShapeUpdate& shape = {});

} // namespace oor::model
