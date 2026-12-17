#include "oor/model/cards/elements/crackTip3DProp/CrackTip3DPropTable.hpp"

#include "oor/model/cards/explicit/ExplicitSupport.hpp"
#include "oor/model/cards/materials/MaterialSupport.hpp"

namespace oor::model
{

namespace
{

constexpr int LAST_FIELD = 4;

} // namespace

std::optional<CrackTip3DPropCard> CrackTip3DPropFormat::read(FieldReader& reader)
{
    CrackTip3DPropCard card;
    card.id = reader.requiredInteger(1, "id");
    card.matId = reader.requiredInteger(2, "matId");
    card.gammaCoefficient = reader.real(3, "gammaCoefficient", CrackTip3DPropCard::DEFAULT_GAMMA);
    card.phiAngle = reader.real(4, "phiAngle", CrackTip3DPropCard::DEFAULT_PHI);
    requireBlankFields(reader, {}, LAST_FIELD);
    if (!reader.failed())
        reader.report(check(card));
    return card;
}

std::optional<CardProblem> CrackTip3DPropFormat::check(const CrackTip3DPropCard& card)
{
    if (const auto problem = checkRequiredId(card.id, "id"))
        return problem;
    if (const auto problem = checkRequiredId(card.matId, "matId"))
        return problem;
    if (const auto problem = checkReal(card.gammaCoefficient, "gammaCoefficient", RealRule::Finite))
        return problem;
    return checkReal(card.phiAngle, "phiAngle", RealRule::Finite);
}

void CrackTip3DPropFormat::write(const CrackTip3DPropCard& card, FieldWriter& writer)
{
    writer.integer(1, card.id);
    writer.integer(2, card.matId);
    writer.realUnlessDefault(3, card.gammaCoefficient, CrackTip3DPropCard::DEFAULT_GAMMA);
    writer.realUnlessDefault(4, card.phiAngle, CrackTip3DPropCard::DEFAULT_PHI);
}

std::uint32_t CrackTip3DPropTable::append(const CrackTip3DPropCard& card, base::CardKey key)
{
    const std::uint32_t row = m_rows.append(key);
    m_id.push(card.id);
    m_matId.push(card.matId);
    m_gammaCoefficient.push(card.gammaCoefficient);
    m_phiAngle.push(card.phiAngle);
    return row;
}

CrackTip3DPropCard CrackTip3DPropTable::card(std::uint32_t row) const
{
    CrackTip3DPropCard card;
    card.id = m_id.get(row);
    card.matId = m_matId.get(row);
    card.gammaCoefficient = m_gammaCoefficient.get(row);
    card.phiAngle = m_phiAngle.get(row);
    return card;
}

void CrackTip3DPropTable::store(std::uint32_t row, const CrackTip3DPropCard& card)
{
    m_id.set(row, card.id);
    m_matId.set(row, card.matId);
    m_gammaCoefficient.set(row, card.gammaCoefficient);
    m_phiAngle.set(row, card.phiAngle);
}

void CrackTip3DPropTable::keepRows(const std::vector<std::uint32_t>& rows)
{
    m_id.keepRows(rows);
    m_matId.keepRows(rows);
    m_gammaCoefficient.keepRows(rows);
    m_phiAngle.keepRows(rows);
}

void CrackTip3DPropTable::visitReferences(std::uint32_t row, ReferenceVisitor& visitor)
{
    // An IsoMat or an AnisoMat3D.
    if (const base::EntityId matId = m_matId.get(row); matId > 0)
        m_matId.set(row, visitor.visit("matId", ReferenceTarget::Material, matId));
}

} // namespace oor::model
