#pragma once

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The symmetryKind words of the format: the symmetry type. Rotational is rotational symmetry, Dihedral dihedral
// symmetry and Axisymmetric the special case of Rotational that models axisymmetric structures.
enum class CyclicSymmetryType : std::uint8_t
{
    Rotational,
    Dihedral,
    Axisymmetric
};

inline constexpr std::array<std::string_view, 3> CYCLIC_SYMMETRY_TYPE_WORDS{"Rotational", "Dihedral", "Axisymmetric"};

// One CyclicSymmetry card: the parameters of a cyclic symmetry analysis.
//
// Record: CyclicSymmetry;segmentCount;symmetryKind
// In this library's numbering segmentCount is field 1 and symmetryKind field 2. segmentCount is an integer greater than
// 0, and symmetryKind has no default on the format, so it is required. With symmetryKind = Axisymmetric every grid
// point must lie on side 1, side 2 or the axis and the plate elements may not have midside grid points: rules between
// this card and the model, which the card does not check. The card names no other card.
struct CyclicSymmetryCard
{
    std::int32_t segments = 0; // segmentCount
    CyclicSymmetryType type = CyclicSymmetryType::Rotational;

    [[nodiscard]] bool operator==(const CyclicSymmetryCard&) const noexcept = default;
};

} // namespace oor::model
