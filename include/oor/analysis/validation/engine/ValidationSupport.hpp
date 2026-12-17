#pragma once

#include "oor/analysis/validation/engine/ValidationCheck.hpp"
#include "oor/analysis/validation/engine/ValidationContext.hpp"
#include "oor/model/cards/parameters/parameter/ParameterCard.hpp"
#include "oor/model/control/case_control/CaseControl.hpp"
#include "oor/model/control/case_control/CaseLineages.hpp"
#include "oor/model/core/CardRegistry.hpp"
#include "oor/model/core/Model.hpp"
#include "oor/model/references/ReferenceVisitor.hpp"

#include <cstdint>
#include <initializer_list>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

// Small helpers the checks share: how to walk the cards of a type, the subcases of the Case Control, and how to say
// things in findings. Nothing here describes the fields of a card.

namespace oor::analysis
{

// Calls fn(card, location) for every live card of a table type, in row order.
template <typename TableT, typename Fn>
void forEachCard(const model::Model& model, Fn&& fn)
{
    const TableT* table = model.findTable<TableT>();
    if (table == nullptr)
        return;
    const std::uint16_t type = model::typeIndexOf<TableT>();
    const std::uint32_t count = static_cast<std::uint32_t>(table->rows().rowCount());
    for (std::uint32_t row = 0; row < count; ++row)
    {
        if (table->rows().isAlive(row))
            fn(table->card(row), model::CardLocation{type, row});
    }
}

// Calls fn(location) for every live card of the card types of a category (and, when given, an ID space), in the order
// of the registry then of the rows.
template <typename Fn>
void forEachCardOfCategory(const model::Model& model, model::CardCategory category, base::IdSpace space, Fn&& fn)
{
    const model::CardRegistry& registry = model::CardRegistry::instance();
    for (std::uint16_t type = 1; type < registry.size(); ++type)
    {
        const model::CardTable* table = model.findTable(type);
        if (table == nullptr || registry.entry(type).info.category != category ||
            registry.entry(type).info.idSpace != space)
            continue;
        for (std::uint32_t row = 0; row < table->rows().rowCount(); ++row)
        {
            if (table->rows().isAlive(row))
                fn(model::CardLocation{type, row});
        }
    }
}

// True when a location is a card of this table type.
template <typename TableT>
[[nodiscard]] bool isType(model::CardLocation location)
{
    return location.table == model::typeIndexOf<TableT>();
}

// The card of this table type at a location (which must be one).
template <typename TableT>
[[nodiscard]] typename TableT::CardType cardAt(const model::Model& model, model::CardLocation location)
{
    return static_cast<const TableT&>(*model.findTable(location.table)).card(location.row);
}

// What a reference target is, for a message: "node", "property", "load set", ...
[[nodiscard]] std::string_view describeTarget(model::ReferenceTarget target) noexcept;

// The name of the card type of a location ("ShellProp").
[[nodiscard]] std::string_view cardNameAt(const model::Model& model, model::CardLocation location);
// The neutral identifier field of this card type, as declared first in its compact layout.
[[nodiscard]] std::string idFieldAt(const model::Model& model, model::CardLocation location);
[[nodiscard]] std::string cardLabels(const model::Model& model, std::initializer_list<std::string_view> cardTypes,
                                     std::string_view conjunction = "or");
// The keyword of a field of a card type in a message ("offset" for the field `offset` of ShellQuad4).
// True when `name` is one of `names`.
[[nodiscard]] bool isOneOf(std::string_view name, std::initializer_list<std::string_view> names) noexcept;
// The Parameter of this name (the last one when it is given twice), nothing when the model has none.
[[nodiscard]] std::optional<model::ParameterCard> findParameter(const model::Model& model, std::string_view name);

// The names of the cards of the model that the library keeps as text: a card it does not know, or a card of a type it
// knows that could not be read (tolerant mode). Each name is as the deck writes it, so a card that could not be read
// has the neutral name of its type ("Node").
[[nodiscard]] std::set<std::string> unknownCardNames(const model::Model& model);
// True when the deck is a heat transfer analysis (ApplicationKind HEAT): the structural rules about constraints do not
// apply.
[[nodiscard]] bool isHeatTransfer(const model::Model& root);

// True when the Bulk Data has Parameter HeatStaticAnalysis,Yes: a SOL 101 deck that computes a steady-state heat
// transfer in its first subcase and a thermal stress analysis in the second (format, Parameter HeatStaticAnalysis), so
// that it holds thermal and structural materials, and its TemperatureSelection(TemperatureLoadPart) names the heat
// subcase.
[[nodiscard]] bool isHeatThenStress(const model::Model& root);

// The part that a part copies: when the superelement of `model` is a Repeat or Mirror image of another (its
// SuperelementBulkOptions says so), the cards of the image name the IDs of the original (the ShellPressureLoad of a
// mirrored superelement loads the elements of the part it mirrors). Null for the residual structure, for a part that is
// not an image and for an image of nothing.
[[nodiscard]] const model::Model* imageOfPart(const model::Model& model);

// True when a node ID is a grid point of the model (a scalar point is not).
[[nodiscard]] bool isGridPoint(const model::Model& model, base::EntityId nid);
// True when a node ID is a scalar point.
[[nodiscard]] bool isScalarPoint(const model::Model& model, base::EntityId nid);

// The sections of the Case Control that hold an analysis: the top-level subcases (SubcaseStart, SubcaseCombination,
// SYM, SymmetryCombination, RepeatSubcase), in file order. When there is no subcase at all, the global section stands
// for the one analysis (the commands above the first subcase make a deck with no SubcaseStart a single-case deck). The
// sections after an AuxiliaryCase analyse an auxiliary model and are not among them.
[[nodiscard]] std::vector<const model::Subcase*> analysisSubcases(const model::CaseControl& caseControl);
// The sections that hold an analysis of an auxiliary model, in file order: for each AuxiliaryCase section its top-level
// subcases, or the AuxiliaryCase section itself when it has none (as the global section stands for a deck with no
// SubcaseStart).
[[nodiscard]] std::vector<const model::Subcase*> auxiliarySubcases(const model::CaseControl& caseControl);
// The effective integer value of a command of a subcase (its own, else the one it inherits); nothing when the
// command is absent or not an integer. The lineages of the Case Control are made once for a loop over its subcases.
[[nodiscard]] std::optional<std::int64_t> effectiveInteger(const model::CaseLineages& lineages,
                                                           const model::Subcase& subcase, std::string_view command);
// True when the subcase has the command, its own or inherited.
[[nodiscard]] bool hasEffectiveCommand(const model::CaseLineages& lineages, const model::Subcase& subcase,
                                       std::string_view command);

// The solution sequences by kind, for the checks that depend on the type of analysis.
// 101 (statics), 105 (buckling, which starts with a static solution), 106 (nonlinear statics) and 144 (static
// aeroelasticity); no other sequence, whatever its subcases are.
[[nodiscard]] bool isStaticSolution(std::int64_t sol) noexcept;
[[nodiscard]] bool isDynamicSolution(std::int64_t sol) noexcept; // normal modes and the dynamic response sequences

// The sets that the constraint set `id` stands for: itself and, through the SinglePointConstrUnion (command
// model::SINGLE_POINT_CONSTR_SELECTION) or MultiPointConstrUnion (command model::MULTI_POINT_CONSTR_SELECTION) cards
// that combine sets, every set it contains, sorted.
[[nodiscard]] std::vector<base::EntityId> expandedConstraintSet(const model::Model& model, std::string_view command,
                                                                base::EntityId id);

// The constraint sets the Case Control selects with the command model::SINGLE_POINT_CONSTR_SELECTION or
// model::MULTI_POINT_CONSTR_SELECTION (`command`), one selection for each distinct choice of the analysis subcases: the
// sets of the card IDs the command names, each expanded through the SinglePointConstrUnion or MultiPointConstrUnion
// that combines them (the leaf IDs and the combining ID, sorted). A subcase without the command makes no selection.
//
// `root` is the residual structure, which holds the Case Control of the deck, and `model` the model whose cards are
// judged, the residual structure or a part: the Case Control applies to every part (a part has none of its own), and
// the union cards that expand a selection are the ones of `model`.
//
// When no subcase has the command (a deck read without Case Control, or a model made in memory) nothing says which
// sets are used together, so each set ID the command could name makes a selection of its own: the ID of the Bulk Data
// cards of that command (SinglePointConstr and SinglePointConstrList cards, or MultiPointConstr cards) and the ID of
// each union card, with the sets it combines. Two sets that no union combines are alternatives and are never judged
// together.
[[nodiscard]] std::vector<std::vector<base::EntityId>> constraintSelections(const model::Model& root,
                                                                            const model::Model& model,
                                                                            std::string_view command);

// The multipoint and the single point constraint sets that are active together in an analysis, each expanded and sorted
// as a selection of constraintSelections. Empty `spcSets`: no single point constraint set is selected with these
// multipoint sets (the permanent constraints of the grid points still apply).
struct ConstraintCombination
{
    std::vector<base::EntityId> mpcSets;
    std::vector<base::EntityId> spcSets;
};

// The combinations of multipoint and single point constraint sets the Case Control of `root` makes for the cards of
// `model` (as in constraintSelections), without repeat, sorted by `mpcSets` then `spcSets`. A combination is what ONE
// analysis subcase selects with the two commands: the sets of two subcases are never active together. A subcase that
// selects no multipoint constraint set makes no combination (it has no dependent term for a single point constraint to
// meet).
//
// When a command is named by no subcase:
//   * neither command is named (a deck read without Case Control, a model made in memory): one combination of every
//     multipoint constraint set with every single point constraint set. A Case Control could select any one set of each
//     command, so a single point constraint of any set on the dependent term of any multipoint constraint is a clash
//     that some pair of sets has; taking all the sets together finds exactly these clashes.
//   * only one command is named: the Case Control is taken at its word, the sets of the other command are in the
//     Bulk Data and not used. With multipoint constraints only, each of their selections is a combination with no
//     single point constraint set; with single point constraints only there is no active multipoint constraint, and
//     no combination.
[[nodiscard]] std::vector<ConstraintCombination> constraintCombinations(const model::Model& root,
                                                                        const model::Model& model);

} // namespace oor::analysis
