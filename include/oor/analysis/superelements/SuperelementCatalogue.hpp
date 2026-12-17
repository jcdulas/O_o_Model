#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/superelements/superelementBulkOptions/SuperelementBulkOptionsCard.hpp"
#include "oor/model/core/Model.hpp"

#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace oor::analysis
{

// What a superelement is (the `superelement_type` column of `parts_table`). The SuperelementBulkOptions partType when
// the deck has one (Primary is then a part, or a list superelement when it has no [model;SuperelementPart] section),
// else a part for [model;SuperelementPart], a secondary superelement for SuperelementCopyPoints, a list superelement
// for SuperelementInteriorNodes, SuperelementElemTransfer, SuperelementExteriorPoints and the superelementId of Node.
enum class SuperelementType : std::uint8_t
{
    Primary, // a part superelement: [model;SuperelementPart;n]
    // a main Bulk Data superelement: SuperelementInteriorNodes, the superelementId of Node, SuperelementElemTransfer,
    // SuperelementExteriorPoints
    List,
    Repeat, // SuperelementBulkOptions Repeat: an identical copy of the part referenceSuperelementId
    // SuperelementBulkOptions Mirror: a mirror image of the part referenceSuperelementId (it needs a
    // SuperelementMirrorPlane)
    Mirror,
    External, // SuperelementBulkOptions External: from a database of an earlier run
    // SuperelementBulkOptions partType, the external binary results word: from the result file on unit unitNumber
    ExternalBinaryResults,
    // SuperelementBulkOptions partType, the external matrix file word: from the matrix file on unit unitNumber
    ExternalMatrixFile,
    ExternalPunch, // SuperelementBulkOptions ExternalPunchFile: from the DirectMatrixNodal entries of a punch file
    ExternalReducedModel,  // SuperelementBulkOptions ExternalReducedModel: a reduced order model on unit unitNumber
    Collector,             // SuperelementBulkOptions CollectorSuperelement: holds no point
    Secondary              // SuperelementCopyPoints: an image of a primary, or matrices from an external source
};

// Primary, List, Repeat, ..., as `partsTable` writes them: the neutral word of the SuperelementBulkOptions kind (List
// and Secondary, which no such card gives, name a list superelement and a SuperelementCopyPoints secondary).
[[nodiscard]] std::string superelementTypeName(SuperelementType type);

// One superelement of a deck, with what decides its boundary.
struct SuperelementEntry
{
    base::EntityId seid = 0;
    SuperelementType type = SuperelementType::Primary;
    // The section [model;SuperelementPart] = seid (the one without a MassModel), null when it has none.
    const model::Model* part = nullptr;
    // The model its point IDs are named in: its part, the part of its primary for an image, the main Bulk Data for a
    // list superelement.
    const model::Model* idModel = nullptr;
    // The primary of an image: the referenceSuperelementId of a SuperelementBulkOptions Repeat or Mirror, the
    // primarySuperelementId of a SuperelementCopyPoints (0 for none, or for a SuperelementCopyPoints whose matrices
    // come from an external source).
    base::EntityId imageOf = 0;
    model::SuperelementBulkOptionsMethod method = model::SuperelementBulkOptionsMethod::Auto;
    // a tolerance of 0.0 is the default, the user parameter ConnectionTolerance (1.0E-5 unless the deck
    // sets it).
    double tolerance = 0.0;
    bool hasOwnTolerance = false; // the SuperelementBulkOptions gives a tolerance
    bool checksLocation = true;   // SuperelementBulkOptions location = Yes
    // The superelement downstream of it: the superelementId of the SuperelementTree that lists it as upstream, else the
    // residual structure.
    base::EntityId downstream = 0;
    // SuperelementBulkOptions unitNumber (external binary results, external matrix file, ExternalReducedModel)
    base::EntityId unitNumber = 0;

    [[nodiscard]] bool isExternal() const noexcept;
    // A copy of another superelement (Repeat, Mirror, SuperelementCopyPoints): it has no points of its own.
    [[nodiscard]] bool isImage() const noexcept;
    // A superelement whose points are those of a [model;SuperelementPart] section, its own or its primary's.
    [[nodiscard]] bool hasPartPoints() const noexcept;
};

// The superelements of a deck (every number SuperelementIds finds), with their type, primary, method, tolerance,
// downstream superelement and the model of their IDs; the tolerances of the location search between two of them.
// Built from the residual structure of the deck the model belongs to; holds pointers into that deck, valid while it is
// not edited.
class SuperelementCatalogue
{
public:
    explicit SuperelementCatalogue(const model::Model& model);

    // By ascending number; the residual structure is not one of them.
    [[nodiscard]] const std::vector<SuperelementEntry>& entries() const noexcept { return m_entries; }
    // The entry of a number, or null (0, the residual structure, has none).
    [[nodiscard]] const SuperelementEntry* find(base::EntityId seid) const noexcept;
    [[nodiscard]] const model::Model& residual() const noexcept { return *m_residual; }
    // Parameter ConnectionTolerance, else its format default 1.0E-5.
    [[nodiscard]] double parameterTolerance() const noexcept { return m_parameterTolerance; }

    // The tolerance of the location search between two superelements (0 is the residual structure). The rule of the
    // format: the tolerance of a SuperelementConnection between them, else the tolerance of their
    // SuperelementBulkOptions (SuperelementBulkOptions 0 for the residual structure), else ConnectionTolerance. The
    // format does not say which SuperelementBulkOptions wins when both give one: the larger is taken (an assumption).
    [[nodiscard]] double searchTolerance(base::EntityId first, base::EntityId second) const noexcept;
    // The largest tolerance of any pair (the size of the cells of the search).
    [[nodiscard]] double largestTolerance() const noexcept;
    // The tolerance of the pairs of a SuperelementConnection between superelementIdA and superelementIdB: its
    // tolerance, else the SuperelementBulkOptions tolerance of superelementIdA, else ConnectionTolerance.
    [[nodiscard]] double connectionTolerance(base::EntityId seida, double pairTolerance) const noexcept;

private:
    [[nodiscard]] double ownTolerance(base::EntityId seid) const noexcept;

    const model::Model* m_residual = nullptr;
    std::vector<SuperelementEntry> m_entries;
    double m_parameterTolerance = 1.0e-5;
    double m_residualTolerance = 0.0; // SuperelementBulkOptions 0 tolerance; 0 when not given
    // The SuperelementConnection TOLs (non-zero) by pair of superelements, the smaller number first.
    std::map<std::pair<base::EntityId, base::EntityId>, double> m_connectionTolerances;
};

} // namespace oor::analysis
