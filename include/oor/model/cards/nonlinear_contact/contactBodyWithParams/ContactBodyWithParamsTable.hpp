#pragma once

#include "oor/model/cards/nonlinear_contact/contactBodyWithParams/ContactBodyWithParamsCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

struct ContactBodyWithParamsFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const ContactBodyWithParamsCard& card);
    [[nodiscard]] static std::optional<ContactBodyWithParamsCard> read(FieldReader& reader);
    static void write(const ContactBodyWithParamsCard& card, FieldWriter& writer);
};

// All the ContactBodyWithParams cards. The id is unique among them (IdSpace::PerCardType, category ContactBody, shared
// with ContactFaceRegion and ContactNodeRegion, which a ContactPair also names). The parameter set, the surface and the
// rigid body description are references.
class ContactBodyWithParamsTable final : public TypedTable<ContactBodyWithParamsTable, ContactBodyWithParamsCard>
{
public:
    static constexpr std::string_view NAME = "ContactBodyWithParams";
    static inline const CardTypeInfo INFO{NAME, CardCategory::ContactBody, base::IdSpace::PerCardType};
    using Format = ContactBodyWithParamsFormat;

    ContactBodyWithParamsTable() : m_dimension("ThreeDimensional"), m_behavior("Deformable") {}

    [[nodiscard]] static base::EntityId cardId(const ContactBodyWithParamsCard& card) noexcept { return card.id; }
    std::uint32_t append(const ContactBodyWithParamsCard& card, base::CardKey key);
    [[nodiscard]] ContactBodyWithParamsCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const ContactBodyWithParamsCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& bodyParamsIdColumn() noexcept { return m_bodyParamsId; }
    [[nodiscard]] Column<std::string>& dimensionColumn() noexcept { return m_dimension; }
    [[nodiscard]] Column<std::string>& behaviorColumn() noexcept { return m_behavior; }
    [[nodiscard]] Column<base::EntityId>& surfaceIdColumn() noexcept { return m_surfaceId; }
    [[nodiscard]] Column<base::EntityId>& rigidMotionIdColumn() noexcept { return m_rigidMotionId; }
    [[nodiscard]] Column<std::int32_t>& forceReferencePointColumn() noexcept { return m_forceReferencePoint; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_bodyParamsId;
    Column<std::string> m_dimension;
    Column<std::string> m_behavior;
    Column<base::EntityId> m_surfaceId;
    Column<base::EntityId> m_rigidMotionId;
    Column<std::int32_t> m_forceReferencePoint;
};

} // namespace oor::model
