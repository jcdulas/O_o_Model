#include "AeroCheckSupport.hpp"
#include "oor/analysis/validation/aero/AeroChecks.hpp"
#include "oor/analysis/validation/engine/ValidationContext.hpp"
#include "oor/analysis/validation/engine/ValidationSupport.hpp"
#include "oor/model/cards/aero/aeroMachBoxPanel/AeroMachBoxPanelTable.hpp"

#include <string>

namespace oor::analysis
{

namespace
{

// The AeroFactorList lists wingPointListId, controlPointListId1 and controlPointListId2 of an AeroMachBoxPanel hold the
// (x, y) pairs of the aerodynamic grid points (format), so each has an even number of values. A list that does not
// exist is `ref.unresolved`; a blank controlPointListId1 or controlPointListId2 is 0 and names none.
class AeroMachBoxPanelListsCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{
        "aero.aero-mach-box-panel-lists", base::Severity::Error, "aero",
        "An aerodynamic factor list of a Mach box panel does not hold (x, y) pairs: its number of values is odd."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        const model::Model& model = context.model();
        forEachCard<model::AeroMachBoxPanelTable>(
            model,
            [&](const model::AeroMachBoxPanelCard& card, model::CardLocation where)
            {
                look(model, sink, where, "wingPointListId", card.wingPointListId);
                look(model, sink, where, "controlPointListId1", card.controlPointListId1);
                look(model, sink, where, "controlPointListId2", card.controlPointListId2);
            });
    }

private:
    static void look(const model::Model& model, FindingSink& sink, model::CardLocation where, const char* field,
                     base::EntityId list)
    {
        const std::optional<std::size_t> size = aeroFactorListSize(model, list);
        if (size && *size % 2 != 0)
        {
            sink.reportCard(where, field,
                            "the " + std::string("AeroFactorList") + " " + std::to_string(list) + " holds " +
                                std::to_string(*size) + " values, and the (x, y) pairs need an even number",
                            "give a x and a y for each point");
        }
    }
};

} // namespace

void addAeroMachBoxPanelListsCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<AeroMachBoxPanelListsCheck>());
}

} // namespace oor::analysis
