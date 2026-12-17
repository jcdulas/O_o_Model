#include "oor/analysis/validation/design/DesignChecks.hpp"
#include "oor/analysis/validation/engine/ValidationSupport.hpp"
#include "oor/model/cards/optimisation/designVar/DesignVarTable.hpp"
#include "oor/model/design/DesignModel.hpp"

namespace oor::analysis
{

namespace
{

// A design variable that no relation, DesignVarLink, DesignNodeMove, DesignShapeBasis, DesignBoundaryShape,
// DesignRespCombined or DesignRespUserRoutine uses changes nothing in the model and costs the optimiser a column of the
// sensitivity matrix. A deck sometimes keeps such variables on purpose, so this is information, and a variable that a
// DesignVarLink makes dependent on others and that nothing uses counts as unused.
class UnusedVariableCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{"design.unused-variable", base::Severity::Info, "design",
                                    "A design variable that no relation, link or response uses."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        const model::DesignModel design = model::DesignModel::read(context.model());
        for (const model::DesignVariable& variable : design.variables())
        {
            if (!design.isUsed(variable.id))
                sink.reportCard(model::CardLocation{model::typeIndexOf<model::DesignVarTable>(), variable.row}, "id",
                                "no relation, " + std::string("DesignVarLink") + ", " + std::string("DesignNodeMove") +
                                    ", " + std::string("DesignShapeBasis") + ", " +
                                    std::string("DesignLoadRelationLinear") + ", " +
                                    std::string("DesignControlSurface") + ", " + std::string("DesignRespCombined") +
                                    " or " + std::string("DesignRespUserRoutine") + " uses the design variable " +
                                    std::to_string(variable.id) + " (" + variable.label + ")",
                                "remove the " + std::string("DesignVar") + ", or add the relation that uses it");
        }
    }
};

} // namespace

void addUnusedVariableCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<UnusedVariableCheck>());
}

} // namespace oor::analysis
