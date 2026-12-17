#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// The Yes or No of the dampingInStiffness and printEigenvalues fields of a HybridDamping, both defaulting to No. The
// enumerators are numbered in the order of HYBRID_DAMPING_OPTION_WORDS.
enum class HybridDampingOption : std::uint8_t
{
    No, // the default
    Yes
};

inline constexpr std::array<std::string_view, 2> HYBRID_DAMPING_OPTION_WORDS{"No", "Yes"};

// One HybridDamping card: the hybrid modal damping of a direct dynamic solution. The modes of the structure come from
// the eigenvalue method methodId, and the modal damping from the TableModalDamping modalDampingTableId.
//
// Record: HybridDamping;id;methodId;modalDampingTableId;dampingInStiffness;printEigenvalues
// ID, methodId and modalDampingTableId are required. A HybridDampingRotorOptions (field hybridDampingId) and a
// RotorHybridDamping name the card by its ID. dampingInStiffness Yes puts the modal damping in the complex stiffness
// matrix as structural damping; printEigenvalues Yes prints the eigenvalue summary of the hybrid damping calculation.
struct HybridDampingCard
{
    base::EntityId id = 0;                  // unique among the HybridDamping cards
    // the eigenvalue method that gives the modes (LanczosEigenMethod, RealEigenMethod, ...)
    base::EntityId methodId = 0;
    base::EntityId modalDampingTableId = 0; // the TableModalDamping that gives the modal damping
    HybridDampingOption dampingInStiffness = HybridDampingOption::No;
    HybridDampingOption printEigenvalues = HybridDampingOption::No;
};

} // namespace oor::model
