#pragma once

#include "oor/model/cards/sets/aeroPrismNodeSet/AeroPrismNodeSetCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct AeroPrismNodeSetFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const AeroPrismNodeSetCard& card);
    [[nodiscard]] static std::optional<AeroPrismNodeSetCard> read(FieldReader& reader);
    static void write(const AeroPrismNodeSetCard& card, FieldWriter& writer);
};

// All the AeroPrismNodeSet cards, in the category Set. The ID is a set ID shared by the cards that have it
// (IdSpace::Group), so the ReferenceTarget::Set of a spline finds it as it finds an IdList or a TypedIdList. The
// aeroPanelId is a reference to an aerodynamic panel or body.
class AeroPrismNodeSetTable final : public TypedTable<AeroPrismNodeSetTable, AeroPrismNodeSetCard>
{
public:
    static constexpr std::string_view NAME = "AeroPrismNodeSet";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Set, base::IdSpace::Group};
    using Format = AeroPrismNodeSetFormat;

    [[nodiscard]] static base::EntityId cardId(const AeroPrismNodeSetCard& card) noexcept { return card.id; }
    std::uint32_t append(const AeroPrismNodeSetCard& card, base::CardKey key);
    [[nodiscard]] AeroPrismNodeSetCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const AeroPrismNodeSetCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<base::EntityId>& aeroPanelIdColumn() noexcept { return m_aeroPanelId; }
    [[nodiscard]] Column<double>& spanStartColumn() noexcept { return m_spanStart; }
    [[nodiscard]] Column<double>& spanEndColumn() noexcept { return m_spanEnd; }
    [[nodiscard]] Column<double>& chordStartColumn() noexcept { return m_chordStart; }
    [[nodiscard]] Column<double>& chordEndColumn() noexcept { return m_chordEnd; }
    [[nodiscard]] Column<double>& zMaximumColumn() noexcept { return m_zMaximum; }
    [[nodiscard]] Column<double>& zMinimumColumn() noexcept { return m_zMinimum; }

private:
    Column<base::EntityId> m_id;
    Column<base::EntityId> m_aeroPanelId;
    Column<double> m_spanStart;
    Column<double> m_spanEnd;
    Column<double> m_chordStart;
    Column<double> m_chordEnd;
    Column<double> m_zMaximum;
    Column<double> m_zMinimum;
};

} // namespace oor::model
