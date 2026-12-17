#include "oor/analysis/validation/compatibility/CompatibilityChecks.hpp"
#include "oor/analysis/validation/engine/ValidationSupport.hpp"
#include "oor/base/text/TextUtilities.hpp"
#include "oor/model/cards/properties/tiltingPadBearingProp/TiltingPadBearingPropTable.hpp"
#include "oor/model/cards/properties/userElemService/UserElemServiceTable.hpp"

#include <string>

namespace oor::analysis
{

namespace
{

// A TiltingPadBearingProp has the number of a UserElemService and of a Bushing2DProp. The UserElemService names the
// routine that computes the bearing: without it, the TiltingPadBearingProp is data that no service reads. The
// Bushing2DProp is the business of ref.unresolved.
class TiltingPadBearingPropServiceCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{"compat.tilting-pad-bearing-prop-service", base::Severity::Error, "compatibility",
                                    "A tilting pad bearing property has no user element service of its number that "
                                    "calls the tilting pad bearing routine."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        const model::Model& model = context.model();
        const model::UserElemServiceTable* services = model.findTable<model::UserElemServiceTable>();
        forEachCard<model::TiltingPadBearingPropTable>(
            model,
            [&](const model::TiltingPadBearingPropCard& card, model::CardLocation where)
            {
                const std::string pidField = std::string("id");
                const std::string unameField = std::string("userRoutineName");
                const std::optional<model::CardLocation> service =
                    services == nullptr
                        ? std::nullopt
                        : model.locateInType(model::typeIndexOf<model::UserElemServiceTable>(), card.id);
                if (!service)
                {
                    sink.reportCard(
                        where, "id",
                        "no " + std::string("UserElemService") + " has the " + pidField + " " + std::to_string(card.id),
                        "add an " + std::string("UserElemService") + " with this " + pidField + " and the " +
                            unameField + " of the routine");
                    return;
                }
                // The name is that of a routine of the user: only its absence is an error.
                if (services->card(service->row).userRoutineName.empty())
                    sink.reportCard(where, "id",
                                    "the UserElemService " + std::to_string(card.id) + " has no " + unameField +
                                        ", so it calls no routine for the bearing",
                                    "give the " + unameField + " of the UserElemService");
            });
    }
};

} // namespace

void addTiltingPadBearingPropServiceCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<TiltingPadBearingPropServiceCheck>());
}

} // namespace oor::analysis
