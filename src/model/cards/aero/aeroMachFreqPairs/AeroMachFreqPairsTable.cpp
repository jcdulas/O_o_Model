#include "oor/model/cards/aero/aeroMachFreqPairs/AeroMachFreqPairsTable.hpp"

#include "oor/model/cards/explicit/ExplicitSupport.hpp"

namespace oor::model
{

namespace
{

constexpr int LAST_FIELD = 8;

// The two fields of pair `index` (counted from 0): machNumber in the odd field, reducedFreq in the even one after it.
constexpr int machField(std::size_t index) noexcept
{
    return 1 + 2 * static_cast<int>(index);
}

std::vector<std::array<double, 2>> toArrays(const std::vector<AeroMachFreqPairsPair>& pairs)
{
    std::vector<std::array<double, 2>> arrays;
    arrays.reserve(pairs.size());
    for (const AeroMachFreqPairsPair& pair : pairs)
        arrays.push_back({pair.mach, pair.frequency});
    return arrays;
}

} // namespace

std::optional<AeroMachFreqPairsCard> AeroMachFreqPairsFormat::read(FieldReader& reader)
{
    AeroMachFreqPairsCard card;
    for (std::size_t index = 0; index < AERO_MACH_FREQ_PAIRS_MAX_PAIRS; ++index)
    {
        const int field = machField(index);
        // A pair with neither field is skipped; one field alone is an error.
        if (reader.isBlank(field) && reader.isBlank(field + 1))
            continue;
        AeroMachFreqPairsPair pair;
        pair.mach = reader.requiredReal(field, "machNumber");
        pair.frequency = reader.requiredReal(field + 1, "reducedFreq");
        card.pairs.push_back(pair);
    }
    if (reader.lastUsedField() > LAST_FIELD)
        reader.error("card.bad-value",
                     "an " + std::string(reader.cardName()) + " has 8 fields and no continuation line", "");
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> AeroMachFreqPairsFormat::check(const AeroMachFreqPairsCard& card)
{
    if (card.pairs.empty())
        return CardProblem{"card.missing-field", "the card needs at least one pair ({field} and {field:reducedFreq1})",
                           "machNumber1"};
    if (card.pairs.size() > AERO_MACH_FREQ_PAIRS_MAX_PAIRS)
        return CardProblem{"card.bad-value", "the card holds at most 4 pairs; use several cards", "machNumber"};
    for (const AeroMachFreqPairsPair& pair : card.pairs)
    {
        if (const auto problem = checkReal(pair.mach, "machNumber", RealRule::NonNegative))
            return problem;
        if (const auto problem = checkReal(pair.frequency, "reducedFreq", RealRule::Positive))
            return problem;
    }
    return std::nullopt;
}

void AeroMachFreqPairsFormat::write(const AeroMachFreqPairsCard& card, FieldWriter& writer)
{
    for (std::size_t index = 0; index < card.pairs.size(); ++index)
    {
        writer.real(machField(index), card.pairs[index].mach);
        writer.real(machField(index) + 1, card.pairs[index].frequency);
    }
}

std::uint32_t AeroMachFreqPairsTable::append(const AeroMachFreqPairsCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    m_pairs.push(toArrays(card.pairs));
    return row;
}

AeroMachFreqPairsCard AeroMachFreqPairsTable::card(std::uint32_t row) const
{
    AeroMachFreqPairsCard card;
    for (const std::array<double, 2>& pair : m_pairs.get(row))
        card.pairs.push_back(AeroMachFreqPairsPair{pair[0], pair[1]});
    return card;
}

void AeroMachFreqPairsTable::store(std::uint32_t row, const AeroMachFreqPairsCard& card)
{
    m_pairs.set(row, toArrays(card.pairs));
}

void AeroMachFreqPairsTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_pairs.keepRows(rows);
}

} // namespace oor::model
