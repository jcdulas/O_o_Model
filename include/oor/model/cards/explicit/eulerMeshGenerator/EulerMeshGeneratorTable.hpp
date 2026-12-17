#pragma once

#include "oor/model/cards/explicit/eulerMeshGenerator/EulerMeshGeneratorCard.hpp"
#include "oor/model/core/TypedTable.hpp"
#include "oor/model/storage/CardRows.hpp"
#include "oor/model/storage/Column.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

struct EulerMeshGeneratorFormat
{
    // The first thing wrong with the values of a card, if anything (used by read and by editing).
    [[nodiscard]] static std::optional<CardProblem> check(const EulerMeshGeneratorCard& card);
    [[nodiscard]] static std::optional<EulerMeshGeneratorCard> read(FieldReader& reader);
    static void write(const EulerMeshGeneratorCard& card, FieldWriter& writer);

    // Gives the fields whose default depends on another field the value of that field (originX, originY, originZ of a
    // Box mesh from the reference point; resizeTableIdY, resizeTableIdZ from resizeTableIdX; cubeCountY, cubeCountZ
    // from cubeCountX; partitionCountY, partitionCountZ from partitionCountX), where they are blank. The reader and the
    // Python constructor both call it, so a card built in memory is the card the text reads back as.
    static void resolveDefaults(EulerMeshGeneratorCard& card);
};

// All the EulerMeshGenerator cards. The id is unique among the EulerMeshGenerator cards (IdSpace::PerCardType) and is
// in the category EulerMesh, which an EulerLagrangeCoupling, an EulerBarrier or a flow boundary names. An
// EulerMeshGenerator names a property (EulerProp or EulerRegionProp), another mesh (subMeshId), tables of resizing, a
// coordinate system and the EulerMeshBias cards of the three directions.
class EulerMeshGeneratorTable final : public TypedTable<EulerMeshGeneratorTable, EulerMeshGeneratorCard>
{
public:
    static constexpr std::string_view NAME = "EulerMeshGenerator";
    static inline const CardTypeInfo INFO{NAME, CardCategory::EulerMesh, base::IdSpace::PerCardType};
    using Format = EulerMeshGeneratorFormat;

    [[nodiscard]] static base::EntityId cardId(const EulerMeshGeneratorCard& card) noexcept { return card.id; }
    std::uint32_t append(const EulerMeshGeneratorCard& card, base::CardKey key);
    [[nodiscard]] EulerMeshGeneratorCard card(std::uint32_t row) const { return m_cards.get(row); }
    void store(std::uint32_t row, const EulerMeshGeneratorCard& card);
    void keepRows(const std::vector<std::uint32_t>& rows);

    [[nodiscard]] base::EntityId idAtRow(std::uint32_t row) const { return m_id.get(row); }
    void setIdAtRow(std::uint32_t row, base::EntityId id);
    void visitReferences(std::uint32_t row, ReferenceVisitor& visitor) override;

    [[nodiscard]] Column<base::EntityId>& idColumn() noexcept { return m_id; }

private:
    Column<base::EntityId> m_id;
    CardRows<EulerMeshGeneratorCard> m_cards;
};

} // namespace oor::model
