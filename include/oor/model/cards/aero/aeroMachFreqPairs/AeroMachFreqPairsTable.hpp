#pragma once

#include "oor/model/cards/aero/aeroMachFreqPairs/AeroMachFreqPairsCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"
#include "oor/model/storage/VariableLengthColumn.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace oor::model
{

struct AeroMachFreqPairsFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroMachFreqPairsCard& card);
    [[nodiscard]] static std::optional<AeroMachFreqPairsCard> read(FieldReader& reader);
    static void write(const AeroMachFreqPairsCard& card, FieldWriter& writer);
};

// All the AeroMachFreqPairs cards, in the category Aero. A card has no ID (IdSpace::None) and a model may have as many
// as it likes. The pairs (Mach number, frequency) of all the cards are one column of lists.
class AeroMachFreqPairsTable final : public TypedTable<AeroMachFreqPairsTable, AeroMachFreqPairsCard>
{
public:
    static constexpr std::string_view NAME = "AeroMachFreqPairs";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Aero, base::IdSpace::None};
    using Format = AeroMachFreqPairsFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroMachFreqPairsCard&) noexcept { return 0; }
    std::uint32_t append(const AeroMachFreqPairsCard& card, base::CardKey key);
    [[nodiscard]] AeroMachFreqPairsCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const AeroMachFreqPairsCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t) const { return 0; }
    void setIdAtRow(std::uint32_t, base::EntityId) {}
    void visitReferences(std::uint32_t, ReferenceVisitor&) override {} // the numbers are reals

    // The pairs of a card without copying them: (Mach number, frequency).
    [[nodiscard]] std::span<const std::array<double, 2>> pairsAt(std::uint32_t row) const { return m_pairs.get(row); }

    [[nodiscard]] VariableLengthColumn<std::array<double, 2>>& pairsColumn() noexcept { return m_pairs; }

private:
    VariableLengthColumn<std::array<double, 2>> m_pairs;
};

} // namespace oor::model
