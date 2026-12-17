#include "oor/model/cards/optimisation/designRespCombined/DesignRespCombinedTable.hpp"

#include "oor/base/text/NumberFormatter.hpp"
#include "oor/base/text/NumberParser.hpp"
#include "oor/base/text/TextUtilities.hpp"
#include "oor/model/cards/explicit/ExplicitSupport.hpp"
#include "oor/model/cards/optimisation/DesignValue.hpp"
#include "oor/model/cards/optimisation/ResponseArguments.hpp"

#include <algorithm>

namespace oor::model
{

namespace
{

constexpr int FIRST_GROUP_FIELD = 9;

bool isOneOf(std::string_view word, std::span<const std::string_view> words) noexcept
{
    return std::find(words.begin(), words.end(), word) != words.end();
}

} // namespace

std::optional<DesignRespCombinedCard> DesignRespCombinedFormat::read(FieldReader& reader)
{
    DesignRespCombinedCard card;
    card.id = reader.requiredInteger(1, "id");
    card.entryLabel = std::string(reader.text(2));
    if (card.entryLabel.empty())
        reader.error("card.missing-field", std::string("entryLabel") + " is required", "entryLabel");
    // equationId or function: an integer is the equation, anything else the name of a function.
    const std::string_view third = reader.text(3);
    if (third.empty())
        reader.error("card.missing-field",
                     std::string("equationId") + " or " + std::string("function") + " is required", "equationId");
    else if (base::NumberParser::parseInteger(third))
        card.equationId = reader.requiredInteger(3, "equationId");
    else
        card.function = std::string(third);
    card.regionId = reader.integer(4, "regionId", 0);
    card.methodName = std::string(reader.text(5));
    card.constant1 = reader.real(6, "constant1", DesignRespCombinedCard::defaultConstant1Of(card.function));
    card.constant2 = reader.real(7, "constant2", DesignRespCombinedCard::defaultConstant2Of(card.function));
    card.constant3 = reader.real(8, "constant3", DesignRespCombinedCard::DEFAULT_CONSTANT3);
    card.groups = readDesignGroups(reader, FIRST_GROUP_FIELD, DESIGN_RESP_COMBINED_GROUPS);
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> DesignRespCombinedFormat::check(const DesignRespCombinedCard& card)
{
    if (const auto problem = checkRequiredId(card.id, "id"))
        return problem;
    if (const auto problem = checkDesignLabel(card.entryLabel, "entryLabel"))
        return problem;
    if (card.function.empty())
    {
        if (const auto problem = checkRequiredId(card.equationId, "equationId"))
            return problem;
    }
    else
    {
        if (card.equationId != 0)
            return CardProblem{"card.bad-value",
                               std::string(CardProblem::FIELD) + " and " + CardProblem::fieldNamed("function") +
                                   " are one field: give an equation or a function, not both",
                               "equationId"};
        if (!isOneOf(card.function, DESIGN_RESP_COMBINED_FUNCTIONS))
            return CardProblem{"card.bad-value",
                               std::string(CardProblem::FIELD) + " must be " +
                                   keywordList(DESIGN_RESP_COMBINED_FUNCTIONS) + ", not " + card.function,
                               "function"};
    }
    if (const auto problem = checkOptionalId(card.regionId, "regionId"))
        return problem;
    if (!card.methodName.empty() && !isOneOf(card.methodName, DESIGN_RESP_COMBINED_METHODS))
        return CardProblem{"card.bad-value",
                           std::string(CardProblem::FIELD) + " must be " + keywordList(DESIGN_RESP_COMBINED_METHODS) +
                               ", not " + card.methodName,
                           "methodName"};
    if (const auto problem = checkReal(card.constant1, "constant1", RealRule::Finite))
        return problem;
    if (const auto problem = checkReal(card.constant2, "constant2", RealRule::Finite))
        return problem;
    if (const auto problem = checkReal(card.constant3, "constant3", RealRule::Finite))
        return problem;
    if (const auto problem = checkEnvelopeFunction(card))
        return problem;
    return checkResponseArguments(card.groups, DESIGN_RESP_COMBINED_GROUPS);
}

// The settings of an envelope function: the parameter and the scale of KreisselmeierSteinhauser above zero and its
// method Minimum, Maximum or blank; the exponent of PNorm at least 2 and no method.
std::optional<CardProblem> DesignRespCombinedFormat::checkEnvelopeFunction(const DesignRespCombinedCard& card)
{
    const bool isKs = card.function == DesignRespCombinedCard::KS_FUNCTION;
    const bool isPNorm = card.function == DesignRespCombinedCard::P_NORM_FUNCTION;
    if (!isKs && !isPNorm)
        return std::nullopt;
    const bool isSide = card.methodName == "Minimum" || card.methodName == "Maximum";
    if (!card.methodName.empty() && (isPNorm || !isSide))
        return CardProblem{"card.bad-value",
                           std::string(CardProblem::FIELD) +
                               (isPNorm ? " must be blank with the function PNorm, not "
                                        : " must be Minimum, Maximum or blank with the function "
                                          "KreisselmeierSteinhauser, not ") +
                               card.methodName,
                           "methodName"};
    if (isKs)
    {
        if (const auto problem = checkReal(card.constant1, "constant1", RealRule::Positive))
            return problem;
        return checkReal(card.constant2, "constant2", RealRule::Positive);
    }
    if (card.constant1 < DesignRespCombinedCard::SMALLEST_P_NORM_EXPONENT)
        return CardProblem{"card.bad-value",
                           std::string(CardProblem::FIELD) + " must be at least 2 with the function PNorm (its "
                                                             "exponent), not " +
                               base::NumberFormatter::formatRealFree(card.constant1),
                           "constant1"};
    return std::nullopt;
}

void DesignRespCombinedFormat::write(const DesignRespCombinedCard& card, FieldWriter& writer)
{
    writer.integer(1, card.id);
    writer.text(2, card.entryLabel);
    if (card.function.empty())
        writer.integer(3, card.equationId);
    else
        writer.text(3, card.function);
    if (card.regionId != 0)
        writer.integer(4, card.regionId);
    writer.text(5, card.methodName);
    writer.realUnlessDefault(6, card.constant1, DesignRespCombinedCard::defaultConstant1Of(card.function));
    writer.realUnlessDefault(7, card.constant2, DesignRespCombinedCard::defaultConstant2Of(card.function));
    writer.realUnlessDefault(8, card.constant3, DesignRespCombinedCard::DEFAULT_CONSTANT3);
    writeDesignGroups(writer, FIRST_GROUP_FIELD, card.groups, DESIGN_RESP_COMBINED_GROUPS);
}

std::uint32_t DesignRespCombinedTable::append(const DesignRespCombinedCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    m_id.push(card.id);
    m_cards.push(card);
    return row;
}

void DesignRespCombinedTable::store(std::uint32_t row, const DesignRespCombinedCard& card)
{
    m_id.set(row, card.id);
    m_cards.set(row, card);
}

void DesignRespCombinedTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_id.keepRows(rows);
    m_cards.keepRows(rows);
}

void DesignRespCombinedTable::setIdAtRow(std::uint32_t row, base::EntityId id)
{
    m_id.set(row, id);
    m_cards.edit(row).id = id;
}

void DesignRespCombinedTable::visitReferences(std::uint32_t row, ReferenceVisitor& visitor)
{
    DesignRespCombinedCard& card = m_cards.edit(row);
    visitId(visitor, "equationId", ReferenceTarget::DesignEquation, card.equationId);
    visitResponseArguments(visitor, card.groups);
}

} // namespace oor::model
