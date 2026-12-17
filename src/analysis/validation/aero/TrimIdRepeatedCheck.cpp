#include "oor/analysis/validation/aero/AeroChecks.hpp"
#include "oor/analysis/validation/engine/SharedIds.hpp"

namespace oor::analysis
{

namespace
{

// The Case Control TrimSelection names a trim set by its id, whether the card is an AeroTrim or an AeroTrim2, and the
// format wants the id unique among both.
class TrimIdRepeatedCheck final : public ValidationCheck
{
public:
    static constexpr CheckInfo INFO{"aero.trim-id-repeated", base::Severity::Error, "aero",
                                    "Two trim cards of different kinds have the same set number."};

    [[nodiscard]] const CheckInfo& info() const noexcept override { return INFO; }

    void run(const ValidationContext& context, FindingSink& sink) const override
    {
        reportIdsSharedByTypes(context, sink, model::CardCategory::AeroTrimSet, "trim set");
    }
};

} // namespace

void addTrimIdRepeatedCheck(CheckRegistry& registry)
{
    registry.add(std::make_unique<TrimIdRepeatedCheck>());
}

} // namespace oor::analysis
