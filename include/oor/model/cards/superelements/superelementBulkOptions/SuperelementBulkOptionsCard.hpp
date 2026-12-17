#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

enum class SuperelementBulkOptionsType : std::uint8_t
{
    Primary,               // a part superelement ([model;SuperelementPart]) or a list superelement
    Collector,             // a collector: it holds no grid or scalar point
    External,              // an external superelement made by ExternalSuperelementOutput in an earlier job
    ExternalBinaryResults, // external, from a binary result file of an earlier run (unitNumber is its FORTRAN unit)
    ExternalOutput4,       // external, from an OUTPUT4 file of an earlier run (unitNumber is its FORTRAN unit)
    ExternalPunch,         // external, from a PunchFile file with DirectMatrixNodal entries of an earlier run
    Repeat,                // an identical copy of the superelement referenceSuperelementId (a secondary superelement)
    // a mirror image of the superelement referenceSuperelementId (a secondary superelement; it needs a
    // SuperelementMirrorPlane)
    Mirror,
    ExternalReducedModel // a smart superelement with a FMU on the FORTRAN unit unitNumber
};

inline constexpr std::array<std::string_view, 9> SUPERELEMENT_BULK_TYPE_WORDS{"Primary",
                                                                              "CollectorSuperelement",
                                                                              "External",
                                                                              "ExternalBinaryResults",
                                                                              "ExternalMatrixFile",
                                                                              "ExternalPunchFile",
                                                                              "Repeat",
                                                                              "Mirror",
                                                                              "ExternalReducedModel"};

// method: how the boundary points are searched. Manual asks for SuperelementConnection cards.
enum class SuperelementBulkOptionsMethod : std::uint8_t
{
    Auto,
    Manual
};

inline constexpr std::array<std::string_view, 2> SUPERELEMENT_BULK_METHOD_WORDS{"Automatic", "Manual"};

// location: whether the points of a manual connection are checked to be at the same place (Yes, the default) or
// connected wherever they are (No).
enum class SuperelementBulkOptionsLocation : std::uint8_t
{
    Yes,
    No
};

inline constexpr std::array<std::string_view, 2> SUPERELEMENT_BULK_LOCATION_WORDS{"Yes", "No"};

// One SuperelementBulkOptions card: the boundary search options of a superelement, and what a repeated, mirrored or
// collector superelement is.
//
// Record: SuperelementBulkOptions;superelementId;partType;referenceSuperelementId;method;tolerance;location;
//     unitNumber
// superelementId is the number of the superelement (0 is valid for the residual structure only to give it a tolerance).
// partType is required. referenceSuperelementId names the primary superelement of a Repeat or a Mirror and is 0
// otherwise. A blank method is Automatic and a blank location is Yes. A tolerance of 0.0 is the default and means that
// the tolerance is taken from the user parameter ConnectionTolerance (1.0E-5 unless the deck says another), which is
// also the default of the tolerance of every SuperelementConnection of the superelement. unitNumber is the unit of the
// binary result file or the OUTPUT4 file of an external superelement of one of those two types, and 0 when blank. The
// card must be in the main Bulk Data. A superelement has one SuperelementBulkOptions, the number is the ID the card is
// filed under (IdSpace::Group, category Superelement), and the card defines the superelement.
struct SuperelementBulkOptionsCard
{
    base::EntityId superelementId = 0;
    SuperelementBulkOptionsType partType = SuperelementBulkOptionsType::Primary;
    base::EntityId referenceSuperelementId = 0;
    SuperelementBulkOptionsMethod method = SuperelementBulkOptionsMethod::Auto;
    double tolerance = 0.0;
    SuperelementBulkOptionsLocation location = SuperelementBulkOptionsLocation::Yes;
    base::EntityId unitNumber = 0;

    [[nodiscard]] bool operator==(const SuperelementBulkOptionsCard&) const noexcept = default;
};

} // namespace oor::model
