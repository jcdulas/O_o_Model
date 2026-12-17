#include "oor/analysis/validation/compatibility/CompatibilityChecks.hpp"
#include "oor/analysis/validation/engine/ValidationSupport.hpp"
#include "oor/model/cards/properties/bushing2DPropFreq/Bushing2DPropFreqTable.hpp"

#include <string>
#include <string_view>

namespace oor::analysis
{

namespace
{

// A Bushing2DPropFreq gives the frequency dependent terms of the Bushing2DProp that has its ID, and the Bushing2DProp
// must exist (its values are the nominal ones). The ID resolves to any property, so a Bushing2DPropFreq with the ID of
// a ShellProp reads without a reference problem and means nothing.
class Bushing2DPropFreqPropertyTypeCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{"compat.bush-prop2d-freq-property-type", base::Severity::Error, "compatibility",
                                    "A frequency-dependent 2D bush property has the ID of a property that is not a 2D "
                                    "bush property."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        const model::Model& model = context.model();
        forEachCard<model::Bushing2DPropFreqTable>(
            model,
            [&](const model::Bushing2DPropFreqCard& card, model::CardLocation where)
            {
                const std::optional<model::CardLocation> property = model.locate(base::IdSpace::Property, card.id);
                if (!property)
                    return; // a property that does not exist is the business of ref.unresolved
                const std::string_view name = cardNameAt(model, *property);
                if (name == "Bushing2DProp")
                    return;
                sink.reportCard(where, "id",
                                "extends property " + std::to_string(card.id) + ", which is a " + std::string(name) +
                                    ": a " + std::string("Bushing2DPropFreq") + " needs a " +
                                    std::string("Bushing2DProp"),
                                "give the " + std::string("Bushing2DPropFreq") + " the " + std::string("id") +
                                    " of a " + std::string("Bushing2DProp"));
            });
    }
};

} // namespace

void addBushing2DPropFreqPropertyTypeCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<Bushing2DPropFreqPropertyTypeCheck>());
}

} // namespace oor::analysis
