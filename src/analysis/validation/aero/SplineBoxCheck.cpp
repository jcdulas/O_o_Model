#include "oor/analysis/validation/aero/AeroChecks.hpp"
#include "oor/analysis/validation/engine/ValidationContext.hpp"
#include "oor/analysis/validation/engine/ValidationSupport.hpp"
#include "oor/model/cards/aero/AeroBoxRanges.hpp"
#include "oor/model/cards/aero/aeroBeamSpline/AeroBeamSplineTable.hpp"
#include "oor/model/cards/aero/aeroSplineEquation/AeroSplineEquationTable.hpp"
#include "oor/model/cards/aero/aeroSurfaceSpline/AeroSurfaceSplineTable.hpp"

#include <string>

namespace oor::analysis
{

namespace
{

// An AeroSurfaceSpline moves the boxes firstBox to lastBox of the panel aerodynamic panel or body, an AeroBeamSpline
// the boxes or body elements firstBox to lastBox, an AeroSplineEquation the box boxId: they must be IDs the panel owns,
// from its id on. With the Mach box method the numbers count the (x, y) pairs of the AeroMachBoxPanel lists, which its
// range counts too. A panel that does not exist is `ref.unresolved`.
class SplineBoxCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{"aero.spline-box", base::Severity::Error, "aero",
                                    "A spline names boxes that its aerodynamic panel does not own."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        const model::Model& model = context.model();
        const model::AeroBoxRanges boxes(model);
        forEachCard<model::AeroSurfaceSplineTable>(
            model,
            [&](const model::AeroSurfaceSplineCard& card, model::CardLocation where)
            {
                look(boxes, sink, where, "firstBox", card.aeroPanelId, card.firstBox);
                look(boxes, sink, where, "lastBox", card.aeroPanelId, card.lastBox);
            });
        forEachCard<model::AeroBeamSplineTable>(model,
                                                [&](const model::AeroBeamSplineCard& card, model::CardLocation where)
                                                {
                                                    look(boxes, sink, where, "firstBox", card.aeroPanelId,
                                                         card.firstBox);
                                                    look(boxes, sink, where, "lastBox", card.aeroPanelId, card.lastBox);
                                                });
        forEachCard<model::AeroSplineEquationTable>(
            model, [&](const model::AeroSplineEquationCard& card, model::CardLocation where)
            { look(boxes, sink, where, "boxId", card.aeroPanelId, card.boxId); });
    }

private:
    static void look(const model::AeroBoxRanges& boxes, FindingSink& sink, model::CardLocation where, const char* field,
                     base::EntityId aeroPanel, base::EntityId box)
    {
        const model::AeroBoxRange* panel = boxes.owner(aeroPanel);
        if (panel == nullptr || panel->panelId != aeroPanel)
            return;
        if (box < panel->panelId || box > panel->lastBox())
        {
            sink.reportCard(where, field,
                            "the box " + std::to_string(box) + " is not one of the boxes " +
                                std::to_string(panel->panelId) + " to " + std::to_string(panel->lastBox()) +
                                " of the panel " + std::to_string(aeroPanel),
                            "name a box of the panel the spline names");
        }
    }
};

} // namespace

void addSplineBoxCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<SplineBoxCheck>());
}

} // namespace oor::analysis
