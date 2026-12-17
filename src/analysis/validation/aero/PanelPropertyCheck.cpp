#include "oor/analysis/validation/aero/AeroChecks.hpp"
#include "oor/analysis/validation/engine/ValidationContext.hpp"
#include "oor/analysis/validation/engine/ValidationSupport.hpp"
#include "oor/model/cards/aero/aeroBody/AeroBodyTable.hpp"
#include "oor/model/cards/aero/aeroLiftingPanel/AeroLiftingPanelTable.hpp"
#include "oor/model/cards/aero/aeroMachBoxPanel/AeroMachBoxPanelTable.hpp"
#include "oor/model/cards/aero/aeroPistonPanel/AeroPistonPanelTable.hpp"
#include "oor/model/cards/aero/aeroStripPanel/AeroStripPanelTable.hpp"

#include <string>

namespace oor::analysis
{

namespace
{

// Each aerodynamic panel or body names a property of its own kind: the AeroLiftingPanel an AeroLiftingPanelProp, the
// AeroBody an AeroBodyProp, and so on (format, the propId fields). The five aerodynamic property cards share one
// number space, so a propId that names an aerodynamic property of another kind resolves, and the card reads it as if it
// were the right one.
class PanelPropertyCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{"aero.panel-property", base::Severity::Error, "aero",
                                    "An aerodynamic panel names an aerodynamic property of another kind."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        const model::Model& model = context.model();
        forEachCard<model::AeroLiftingPanelTable>(
            model, [&](const model::AeroLiftingPanelCard& card, model::CardLocation where)
            { look(model, sink, where, "AeroLiftingPanel", "AeroLiftingPanelProp", card.propId); });
        forEachCard<model::AeroBodyTable>(model, [&](const model::AeroBodyCard& card, model::CardLocation where)
                                          { look(model, sink, where, "AeroBody", "AeroBodyProp", card.propId); });
        forEachCard<model::AeroMachBoxPanelTable>(
            model, [&](const model::AeroMachBoxPanelCard& card, model::CardLocation where)
            { look(model, sink, where, "AeroMachBoxPanel", "AeroMachBoxProp", card.propId); });
        forEachCard<model::AeroStripPanelTable>(
            model, [&](const model::AeroStripPanelCard& card, model::CardLocation where)
            { look(model, sink, where, "AeroStripPanel", "AeroStripProp", card.propId); });
        forEachCard<model::AeroPistonPanelTable>(
            model, [&](const model::AeroPistonPanelCard& card, model::CardLocation where)
            { look(model, sink, where, "AeroPistonPanel", "AeroPistonProp", card.propId); });
    }

private:
    // A property that does not exist is `ref.unresolved`; one of the wrong kind is reported here. `panel` and
    // `expected` are card types; the message names them by their keywords.
    static void look(const model::Model& model, FindingSink& sink, model::CardLocation where, std::string_view panel,
                     std::string_view expected, base::EntityId pid)
    {
        const std::optional<model::CardLocation> property = model.locate(base::IdSpace::AeroProperty, pid);
        if (!property)
            return;
        const std::string_view actual = cardNameAt(model, *property);
        if (actual != expected)
        {
            sink.reportCard(where, "propId",
                            "the property " + std::to_string(pid) + " is a " + std::string(actual) + ", and a " +
                                std::string(panel) + " names a " + std::string(expected),
                            "name a " + std::string(expected) + " card");
        }
    }
};

} // namespace

void addPanelPropertyCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<PanelPropertyCheck>());
}

} // namespace oor::analysis
