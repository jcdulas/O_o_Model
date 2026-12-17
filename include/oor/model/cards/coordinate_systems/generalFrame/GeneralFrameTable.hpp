#pragma once

#include "oor/model/cards/coordinate_systems/generalFrame/GeneralFrameCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/Column.hpp"

#include <array>
#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

struct GeneralFrameFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const GeneralFrameCard& card);
    [[nodiscard]] static std::optional<GeneralFrameCard> read(FieldReader& reader);
    static void write(const GeneralFrameCard& card, FieldWriter& writer);
};

// All the GeneralFrame coordinate systems of a model (in the coordinate system ID space).
class GeneralFrameTable final : public TypedTable<GeneralFrameTable, GeneralFrameCard>
{
public:
    static constexpr std::string_view NAME = "GeneralFrame";
    static inline const CardTypeInfo INFO{NAME, CardCategory::Coordinate, base::IdSpace::Coordinate};
    using Format = GeneralFrameFormat;

    GeneralFrameTable()
        : m_methodName(std::string(GeneralFrameCard::DEFAULT_METHOD_NAME)),
          m_matrixForm(std::string(GeneralFrameCard::DEFAULT_MATRIX_FORM))
    {
    }

    [[nodiscard]] static base::EntityId cardId(const GeneralFrameCard& card) noexcept { return card.id; }
    std::uint32_t append(const GeneralFrameCard& card, base::CardKey key);
    [[nodiscard]] GeneralFrameCard card(std::uint32_t row) const;
    void store(std::uint32_t row, const GeneralFrameCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id) { m_id.set(row, id); }
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }
    [[nodiscard]] Column<std::string>& methodNameColumn() noexcept { return m_methodName; }
    [[nodiscard]] Column<std::string>& matrixFormColumn() noexcept { return m_matrixForm; }
    [[nodiscard]] Column<std::array<base::EntityId, 3>>& angleFunctionIdsColumn() noexcept
    {
        return m_angleFunctionIds;
    }
    [[nodiscard]] Column<base::EntityId>& referenceFrameIdColumn() noexcept { return m_referenceFrameId; }

private:
    Column<base::EntityId> m_id;
    Column<std::string> m_methodName;
    Column<std::string> m_matrixForm;
    Column<std::array<base::EntityId, 3>> m_angleFunctionIds;
    Column<base::EntityId> m_referenceFrameId;
};

} // namespace oor::model
