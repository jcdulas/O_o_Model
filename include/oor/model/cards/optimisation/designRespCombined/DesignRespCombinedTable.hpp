#pragma once

#include "oor/model/cards/optimisation/designRespCombined/DesignRespCombinedCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <array>
#include <optional>
#include <string_view>
#include <vector>

namespace oor::model
{

// The functions the third field may name instead of a DesignEquation: those of the format, then the two
// envelope functions (DesignRespCombinedCard).
inline constexpr std::array<std::string_view, 11> DESIGN_RESP_COMBINED_FUNCTIONS{
    "Sum",     "SafetyFactorMax", "Average",      "SumOfSquares",     "RootSumSquare",
    "Maximum", "Minimum",         "BetaFunction", "MatchedResponses", "KreisselmeierSteinhauser",
    "PNorm"};
// The words methodName may hold.
inline constexpr std::array<std::string_view, 4> DESIGN_RESP_COMBINED_METHODS{"Minimum", "Maximum", "LeastSquares",
                                                                              "BetaFunction"};

struct DesignRespCombinedFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const DesignRespCombinedCard& card);
    // The first thing wrong with the settings of an envelope function (KreisselmeierSteinhauser, PNorm), if anything;
    // nothing for another function or an equation.
    [[nodiscard]] static std::optional<CardProblem> checkEnvelopeFunction(const DesignRespCombinedCard& card);
    [[nodiscard]] static std::optional<DesignRespCombinedCard> read(FieldReader& reader);
    static void write(const DesignRespCombinedCard& card, FieldWriter& writer);
};

// All the DesignRespCombined cards. The ID is in the number space the three response cards share (category
// DesignResponse, IdSpace::PerCardType: the check `design.response-id-repeated` reports a number two of them have); the
// equationId is a DesignEquation, the groups name design variables, responses, relations and grid points.
class DesignRespCombinedTable final : public TypedTable<DesignRespCombinedTable, DesignRespCombinedCard>
{
public:
    static constexpr std::string_view NAME = "DesignRespCombined";
    static inline const CardTypeInfo INFO{NAME, CardCategory::DesignResponse, base::IdSpace::PerCardType};
    using Format = DesignRespCombinedFormat;

    [[nodiscard]] static base::EntityId cardId(const DesignRespCombinedCard& card) noexcept { return card.id; }
    std::uint32_t append(const DesignRespCombinedCard& card, base::CardKey key);
    [[nodiscard]] DesignRespCombinedCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const DesignRespCombinedCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<DesignRespCombinedCard> m_cards;
};

} // namespace oor::model
