#pragma once

#include "oor/model/cards/matrices/monitorElemLoad/MonitorElemLoadCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

struct MonitorElemLoadFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const MonitorElemLoadCard& card);
    [[nodiscard]] static std::optional<MonitorElemLoadCard> read(FieldReader& reader);
    static void write(const MonitorElemLoadCard& card, FieldWriter& writer);
};

// All the MonitorElemLoad cards. A monitor point has no numeric ID (IdSpace::None): it is found by its entryName, which
// the format says is unique (a repeated entryName is reported when the deck is read).
class MonitorElemLoadTable final : public TypedTable<MonitorElemLoadTable, MonitorElemLoadCard>
{
public:
    static constexpr std::string_view NAME = "MonitorElemLoad";
    static inline const CardTypeInfo INFO{NAME, CardCategory::MonitorPoint, base::IdSpace::None};
    using Format = MonitorElemLoadFormat;

    [[nodiscard]] static base::EntityId cardId(const MonitorElemLoadCard&) noexcept { return 0; }
    std::uint32_t append(const MonitorElemLoadCard& card, base::CardKey key);
    [[nodiscard]] MonitorElemLoadCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const MonitorElemLoadCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t) const { return 0; }
    void setIdAtRow(std::uint32_t, base::EntityId) {}
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;
    // Two MonitorElemLoad cards of one entryName are reported.
    void finishRead(Model& model, const ReadContext& context) override;

    [[nodiscard]] Column<std::string>& nameColumn() noexcept { return m_name; }
    [[nodiscard]] Column<std::string>& labelColumn() noexcept { return m_label; }
    [[nodiscard]] Column<std::string>& resultTableColumn() noexcept { return m_resultTable; }
    [[nodiscard]] Column<std::string>& kindColumn() noexcept { return m_kind; }
    [[nodiscard]] Column<std::string>& resultItemColumn() noexcept { return m_resultItem; }
    [[nodiscard]] Column<base::EntityId>& elemIdColumn() noexcept { return m_elemId; }

private:
    Column<std::string> m_name;
    Column<std::string> m_label;
    Column<std::string> m_resultTable;
    Column<std::string> m_kind;
    Column<std::string> m_resultItem;
    Column<base::EntityId> m_elemId;
};

} // namespace oor::model
