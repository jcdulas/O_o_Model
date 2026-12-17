#include "oor/analysis/validation/design/DesignChecks.hpp"
#include "oor/analysis/validation/engine/ValidationSupport.hpp"
#include "oor/base/text/TextUtilities.hpp"
#include "oor/model/cards/optimisation/designConstants/DesignConstantsTable.hpp"
#include "oor/model/cards/optimisation/designElemRelationEquation/DesignElemRelationEquationTable.hpp"
#include "oor/model/cards/optimisation/designFieldConstants/DesignFieldConstantsTable.hpp"
#include "oor/model/cards/optimisation/designMatRelationEquation/DesignMatRelationEquationTable.hpp"
#include "oor/model/cards/optimisation/designPropRelationEquation/DesignPropRelationEquationTable.hpp"
#include "oor/model/cards/optimisation/designRespCombined/DesignRespCombinedTable.hpp"
#include "oor/model/cards/optimisation/designRespUserRoutine/DesignRespUserRoutineTable.hpp"

#include <set>
#include <string>
#include <vector>

namespace oor::analysis
{

namespace
{

// The constants of the "DesignConstants" lines of a DesignPropRelationEquation, DesignMatRelationEquation,
// DesignElemRelationEquation, DesignRespCombined or DesignRespUserRoutine are named by label, which is not an ID that
// `ref.unresolved` follows: the label must be one a DesignConstants or a DesignFieldConstants entry defines, whatever
// the case of the letters. The check needs the whole list of constants, so a deck that has a DesignConstants or
// DesignFieldConstants the library keeps as text (one it could not read) is not judged.
class UndefinedConstantCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{
        "design.undefined-constant", base::Severity::Error, "design",
        "A design relation or response names a constant that no design constant table defines."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        const model::Model& model = context.model();
        // a card kept as text has the name the deck gives it: the keyword of its type
        const std::set<std::string> unread = unknownCardNames(model);
        if (unread.contains(std::string("DesignConstants")) || unread.contains(std::string("DesignFieldConstants")))
            return;
        std::set<std::string> defined;
        forEachCard<model::DesignConstantsTable>(model,
                                                 [&](const model::DesignConstantsCard& card, model::CardLocation)
                                                 {
                                                     for (const model::DesignConstantsEntry& entry : card.entries)
                                                         defined.insert(std::string(entry.label));
                                                 });
        forEachCard<model::DesignFieldConstantsTable>(
            model,
            [&](const model::DesignFieldConstantsCard& card, model::CardLocation)
            {
                for (const model::DesignFieldConstantsEntry& entry : card.entries)
                    defined.insert(std::string(entry.label));
            });

        const auto judge = [&](model::CardLocation where, const std::vector<std::string>& labels)
        {
            for (const std::string& label : labels)
            {
                if (!defined.contains(std::string(label)))
                    sink.reportCard(
                        where, "constantLabels",
                        "the constant " + label + " is not defined by a " + std::string("DesignConstants") + " or a " +
                            std::string("DesignFieldConstants"),
                        "define it with a " + std::string("DesignConstants") + " entry, or correct the label");
            }
        };
        forEachCard<model::DesignPropRelationEquationTable>(
            model, [&](const model::DesignPropRelationEquationCard& card, model::CardLocation where)
            { judge(where, card.labels); });
        forEachCard<model::DesignMatRelationEquationTable>(
            model, [&](const model::DesignMatRelationEquationCard& card, model::CardLocation where)
            { judge(where, card.labels); });
        forEachCard<model::DesignElemRelationEquationTable>(
            model, [&](const model::DesignElemRelationEquationCard& card, model::CardLocation where)
            { judge(where, card.labels); });
        forEachCard<model::DesignRespCombinedTable>(
            model,
            [&](const model::DesignRespCombinedCard& card, model::CardLocation where)
            {
                if (const model::DesignGroup* group = model::findDesignGroup(card.groups, "DesignConstants"))
                    judge(where, group->words);
            });
        forEachCard<model::DesignRespUserRoutineTable>(
            model,
            [&](const model::DesignRespUserRoutineCard& card, model::CardLocation where)
            {
                if (const model::DesignGroup* group = model::findDesignGroup(card.groups, "DesignConstants"))
                    judge(where, group->words);
            });
    }
};

} // namespace

void addUndefinedConstantCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<UndefinedConstantCheck>());
}

} // namespace oor::analysis
