#include "oor/analysis/validation/aero/AeroChecks.hpp"
#include "oor/analysis/validation/engine/ValidationContext.hpp"
#include "oor/analysis/validation/engine/ValidationSupport.hpp"
#include "oor/model/cards/aero/aeroFiniteBeamSpline/AeroFiniteBeamSplineTable.hpp"
#include "oor/model/cards/aero/aeroFiniteSurfaceSpline/AeroFiniteSurfaceSplineTable.hpp"

#include <string>

namespace oor::analysis
{

namespace
{

// The finite surface spline (AeroFiniteSurfaceSpline) and the finite beam spline (AeroFiniteBeamSpline) do not
// interpolate a body: an AeroBody is not supported (format, AeroFiniteSurfaceSpline and
// AeroFiniteBeamSpline). Their aerodynamic panel or body field is optional, so a spline that names none is not judged;
// the aerodynamic panel or body that does not exist is `ref.unresolved`.
class SplineBodyCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{"aero.spline-body", base::Severity::Error, "aero",
                                    "A finite surface or finite beam spline names a slender body, which these splines "
                                    "do not support."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        const model::Model& model = context.model();
        forEachCard<model::AeroFiniteSurfaceSplineTable>(
            model, [&](const model::AeroFiniteSurfaceSplineCard& card, model::CardLocation where)
            { look(model, sink, where, "AeroFiniteSurfaceSpline", card.aeroPanelId); });
        forEachCard<model::AeroFiniteBeamSplineTable>(
            model, [&](const model::AeroFiniteBeamSplineCard& card, model::CardLocation where)
            { look(model, sink, where, "AeroFiniteBeamSpline", card.aeroPanelId); });
    }

private:
    // `spline`: the card type of the spline.
    static void look(const model::Model& model, FindingSink& sink, model::CardLocation where, std::string_view spline,
                     base::EntityId aeroPanel)
    {
        if (aeroPanel == 0)
            return;
        const std::optional<model::CardLocation> panel = model.locate(base::IdSpace::AeroElement, aeroPanel);
        if (panel && cardNameAt(model, *panel) == "AeroBody")
        {
            sink.reportCard(where, "aeroPanelId",
                            "the aerodynamic panel " + std::to_string(aeroPanel) + " is a body, and a " +
                                std::string(spline) + " does not interpolate bodies",
                            "use a " +
                                cardLabels(model, {"AeroSurfaceSpline", "AeroBeamSpline", "AeroSurfaceSplineBoxList",
                                                   "AeroBeamSplineBoxList"}) +
                                " for the body");
        }
    }
};

} // namespace

void addSplineBodyCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<SplineBodyCheck>());
}

} // namespace oor::analysis
