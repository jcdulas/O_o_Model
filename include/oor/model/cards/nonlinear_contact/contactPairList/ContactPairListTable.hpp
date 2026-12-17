#pragma once

#include "oor/model/cards/nonlinear_contact/contactPairList/ContactPairListCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"
#include "oor/model/storage/VariableLengthColumn.hpp"

#include <array>
#include <optional>
#include <vector>

namespace oor::model
{

struct ContactPairListFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const ContactPairListCard& card);
    [[nodiscard]] static std::optional<ContactPairListCard> read(FieldReader& reader);
    static void write(const ContactPairListCard& card, FieldWriter& writer);
};

// All the ContactPairList cards. The id is unique among them (IdSpace::PerCardType, category ContactTable, shared
// with ContactTable), which the ContactSelection command names. The pairs are references to ContactPair cards.
class ContactPairListTable final : public TypedTable<ContactPairListTable, ContactPairListCard>
{
public:
    static constexpr std::string_view NAME = "ContactPairList";
    static inline const CardTypeInfo INFO{NAME, CardCategory::ContactTable, base::IdSpace::PerCardType};
    using Format = ContactPairListFormat;

    [[nodiscard]] static base::EntityId cardId(const ContactPairListCard& card) noexcept { return card.id; }
    std::uint32_t append(const ContactPairListCard& card, base::CardKey key);
    [[nodiscard]] ContactPairListCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const ContactPairListCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] VariableLengthColumn<std::array<base::EntityId, 3>>& runsColumn() noexcept { return m_runs; }

private:
    Column<base::EntityId> m_id;
    VariableLengthColumn<std::array<base::EntityId, 3>> m_runs;
};

} // namespace oor::model
