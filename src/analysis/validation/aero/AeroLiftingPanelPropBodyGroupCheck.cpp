#include "oor/analysis/validation/aero/AeroChecks.hpp"
#include "oor/analysis/validation/engine/ValidationContext.hpp"
#include "oor/analysis/validation/engine/ValidationSupport.hpp"
#include "oor/model/cards/aero/aeroBody/AeroBodyTable.hpp"
#include "oor/model/cards/aero/aeroLiftingPanel/AeroLiftingPanelTable.hpp"
#include "oor/model/cards/aero/aeroLiftingPanelProp/AeroLiftingPanelPropTable.hpp"

#include <string>

namespace oor::analysis
{

namespace
{

// The bodies an AeroLiftingPanelProp lists must be in the same aerodynamic group as the panels ("in the same
// aerodynamic group, as specified in the interferenceGroupId field on the AeroBody entry"); elements of different
// groups are uncoupled (AeroLiftingPanel and AeroBody, interferenceGroupId), so a body of another group than its panel
// does not interact with it. A warning: the run goes on, with an aerodynamic model that is not what the
// AeroLiftingPanelProp says.
class AeroLiftingPanelPropBodyGroupCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{"aero.aero-lifting-panel-prop-body-group", base::Severity::Warning, "aero",
                                    "A body of a lifting panel property is in another interference group than the "
                                    "lifting panel."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        const model::Model& model = context.model();
        const auto* aeroPropCards = model.findTable<model::AeroLiftingPanelPropTable>();
        if (aeroPropCards == nullptr)
            return;
        forEachCard<model::AeroLiftingPanelTable>(
            model,
            [&](const model::AeroLiftingPanelCard& panel, model::CardLocation where)
            {
                const std::optional<model::CardLocation> property =
                    model.locate(base::IdSpace::AeroProperty, panel.propId);
                if (!property || !isType<model::AeroLiftingPanelPropTable>(*property))
                    return;
                for (const base::EntityId id : aeroPropCards->card(property->row).bodies)
                {
                    const std::optional<model::CardLocation> body =
                        id != 0 ? model.locate(base::IdSpace::AeroElement, id) : std::nullopt;
                    // a number that is no AeroBody is reported by `aero.aero-lifting-panel-prop-body-kind`, or by the
                    // references
                    if (!body || !isType<model::AeroBodyTable>(*body))
                        continue;
                    const model::AeroBodyCard card = cardAt<model::AeroBodyTable>(model, *body);
                    if (card.interferenceGroupId != panel.interferenceGroupId)
                    {
                        sink.reportCard(where, "interferenceGroupId",
                                        "the body " + std::to_string(id) + " of the " +
                                            std::string("AeroLiftingPanelProp") + " " + std::to_string(panel.propId) +
                                            " is in the group " + std::to_string(card.interferenceGroupId) +
                                            " and this panel in the group " + std::to_string(panel.interferenceGroupId),
                                        "give the body and the panel the same " + std::string("interferenceGroupId"));
                        return;
                    }
                }
            });
    }
};

} // namespace

void addAeroLiftingPanelPropBodyGroupCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<AeroLiftingPanelPropBodyGroupCheck>());
}

} // namespace oor::analysis
