#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// The units of the damping values of a TableModalDamping card.
enum class DampingType : std::uint8_t
{
    G,    // StructuralDamping: structural damping coefficient (the default)
    Crit, // CriticalDamping: fraction of critical damping
    Q     // QualityFactor: quality factor
};

// One TableModalDamping card: modal damping as a function of natural frequency (selected by ModalDampingSelection in
// Case Control).
//
// Record: TableModalDamping;id;kind;<points: x;y>
// The points follow each other from field 9, two fields each, over as many continuation lines as needed, and the word
// tableEnd ends the table. f is ascending or descending; a repeated f makes a jump (the mean of the two values at it).
// A pair that has Skip in a field is not kept.
struct TableModalDampingCard
{
    base::EntityId id = 0;
    DampingType kind = DampingType::G;
    std::vector<double> x; // the natural frequencies
    std::vector<double> y; // the damping values
};

} // namespace oor::model
