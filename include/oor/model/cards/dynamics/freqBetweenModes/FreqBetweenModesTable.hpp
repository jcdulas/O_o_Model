#pragma once

#include "oor/model/cards/dynamics/freqBetweenModes/FreqBetweenModesCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct FreqBetweenModesFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const FreqBetweenModesCard& card);
    [[nodiscard]] static std::optional<FreqBetweenModesCard> read(FieldReader& reader);
    static void write(const FreqBetweenModesCard& card, FieldWriter& writer);
};

// All the FreqBetweenModes cards. The ID is a frequency set ID shared by the FreqList, FreqLinearSteps, FreqLogSteps,
// FreqBetweenModes, FreqSpreadAroundModes, FreqModeFractions cards (IdSpace::Group).
class FreqBetweenModesTable final : public TypedTable<FreqBetweenModesTable, FreqBetweenModesCard>
{
public:
    static constexpr std::string_view NAME = "FreqBetweenModes";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Frequency, base::IdSpace::Group};
    using Format = FreqBetweenModesFormat;

    [[nodiscard]] static base::EntityId cardId(const FreqBetweenModesCard& card) noexcept { return card.id; }
    std::uint32_t append(const FreqBetweenModesCard& card, base::CardKey key);
    [[nodiscard]] FreqBetweenModesCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const FreqBetweenModesCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t, ReferenceVisitor&) override {} // a FreqBetweenModes refers to no card

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<double>& frequency1Column() noexcept { return m_frequency1; }
    [[nodiscard]] Column<double>& frequency2Column() noexcept { return m_frequency2; }
    [[nodiscard]] Column<std::uint8_t>& kindColumn() noexcept { return m_kind; }
    [[nodiscard]] Column<std::int32_t>& frequencyCountColumn() noexcept { return m_frequencyCount; }
    [[nodiscard]] Column<double>& clusteringColumn() noexcept { return m_clustering; }

private:
    Column<base::EntityId> m_id;
    Column<double> m_frequency1;
    Column<double> m_frequency2;
    Column<std::uint8_t> m_kind;
    Column<std::int32_t> m_frequencyCount{10};
    Column<double> m_clustering{1.0};
};

} // namespace oor::model
