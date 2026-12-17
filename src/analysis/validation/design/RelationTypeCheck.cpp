#include "oor/analysis/validation/design/DesignChecks.hpp"
#include "oor/analysis/validation/engine/ValidationSupport.hpp"
#include "oor/model/cards/optimisation/designPropRelationEquation/DesignPropRelationEquationTable.hpp"

namespace oor::analysis
{

namespace
{

// the property cards CurvedBeamProp, BarShapeProp and BeamShapeProp are not supported by a relation that has an
// equation. (A DesignPropRelationLinear designs them: their dimensions are the fields the DesignPropRelationLinear
// names.)
class RelationTypeCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{
        "design.relation-type", base::Severity::Error, "design",
        "A design property relation by equation names a property card that the format says it does not "
        "support."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        forEachCard<model::DesignPropRelationEquationTable>(
            context.model(),
            [&](const model::DesignPropRelationEquationCard& card, model::CardLocation where)
            {
                if (isOneOf(card.kind, {"CurvedBeamProp", "BarShapeProp", "BeamShapeProp"}))
                {
                    const model::Model& model = context.model();
                    sink.reportCard(where, "kind",
                                    "a " + std::string("DesignPropRelationEquation") +
                                        " does not support the property type " + card.kind,
                                    "use a " + std::string("DesignPropRelationLinear") + " for the dimensions, or a " +
                                        std::string("DesignPropRelationEquation") + " on a " +
                                        cardLabels(model, {"BarProp", "BeamProp"}));
                }
            });
    }
};

} // namespace

void addRelationTypeCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<RelationTypeCheck>());
}

} // namespace oor::analysis
