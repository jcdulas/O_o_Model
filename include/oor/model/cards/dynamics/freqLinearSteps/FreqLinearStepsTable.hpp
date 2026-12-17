#pragma once

#include "oor/model/cards/dynamics/freqLinearSteps/FreqLinearStepsCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct FreqLinearStepsFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const FreqLinearStepsCard& card);
    [[nodiscard]] static std::optional<FreqLinearStepsCard> read(FieldReader& reader);
    static void write(const FreqLinearStepsCard& card, FieldWriter& writer);
};

// All the FreqLinearSteps cards. The ID is a frequency set ID shared by the FreqList, FreqLinearSteps and
// FreqLogSteps cards (IdSpace::Group).
class FreqLinearStepsTable final : public TypedTable<FreqLinearStepsTable, FreqLinearStepsCard>
{
public:
    static constexpr std::string_view NAME = "FreqLinearSteps";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Frequency, base::IdSpace::Group};
    using Format = FreqLinearStepsFormat;

    [[nodiscard]] static base::EntityId cardId(const FreqLinearStepsCard& card) noexcept { return card.id; }
    std::uint32_t append(const FreqLinearStepsCard& card, base::CardKey key);
    [[nodiscard]] FreqLinearStepsCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const FreqLinearStepsCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t, ReferenceVisitor&) override {} // a FreqLinearSteps refers to no card

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<double>& frequency1Column() noexcept { return m_frequency1; }
    [[nodiscard]] Column<double>& frequencyIncrementColumn() noexcept { return m_frequencyIncrement; }
    [[nodiscard]] Column<std::int32_t>& incrementCountColumn() noexcept { return m_incrementCount; }

private:
    Column<base::EntityId> m_id;
    Column<double> m_frequency1;
    Column<double> m_frequencyIncrement;
    Column<std::int32_t> m_incrementCount{1};
};

} // namespace oor::model
