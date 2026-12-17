#pragma once

#include "oor/model/cards/dynamics/freqLogSteps/FreqLogStepsCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct FreqLogStepsFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const FreqLogStepsCard& card);
    [[nodiscard]] static std::optional<FreqLogStepsCard> read(FieldReader& reader);
    static void write(const FreqLogStepsCard& card, FieldWriter& writer);
};

// All the FreqLogSteps cards. The ID is a frequency set ID shared by the FreqList, FreqLinearSteps and FreqLogSteps
// cards (IdSpace::Group).
class FreqLogStepsTable final : public TypedTable<FreqLogStepsTable, FreqLogStepsCard>
{
public:
    static constexpr std::string_view NAME = "FreqLogSteps";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Frequency, base::IdSpace::Group};
    using Format = FreqLogStepsFormat;

    [[nodiscard]] static base::EntityId cardId(const FreqLogStepsCard& card) noexcept { return card.id; }
    std::uint32_t append(const FreqLogStepsCard& card, base::CardKey key);
    [[nodiscard]] FreqLogStepsCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const FreqLogStepsCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t, ReferenceVisitor&) override {} // a FreqLogSteps refers to no card

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<double>& frequency1Column() noexcept { return m_frequency1; }
    [[nodiscard]] Column<double>& frequency2Column() noexcept { return m_frequency2; }
    [[nodiscard]] Column<std::int32_t>& intervalCountColumn() noexcept { return m_intervalCount; }

private:
    Column<base::EntityId> m_id;
    Column<double> m_frequency1;
    Column<double> m_frequency2;
    Column<std::int32_t> m_intervalCount{1};
};

} // namespace oor::model
