#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One GeneralizedDofSet card: degrees of freedom of the generalized set (q-set).
//
// Record: GeneralizedDofSet;<pairs: node;components>
// and, for more than four points, the same pairs on the continuation lines. node<i> is a grid or scalar point,
// components<i> the digits of its components as one number (0 for a scalar point). The card has no ID: it adds to the
// q-set of the model.
struct GeneralizedDofSetCard
{
    std::vector<DofPair> dofs;
};

} // namespace oor::model
