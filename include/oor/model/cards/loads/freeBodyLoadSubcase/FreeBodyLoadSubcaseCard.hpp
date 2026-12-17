#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <string_view>

namespace oor::model
{

// The letters of the excludedForces of a FreeBodyLoadSubcase: the types of grid point force that are left out of the
// subsystem (any combination of them): S the forces of the single point constraints, M those of the multipoint
// constraints, realValue, L and P the applied loads, D the DirectMatrixNodal matrices and every other type the format
// does not name.
inline constexpr std::string_view FREE_BODY_EXCLUSION_LETTERS = "SMALPD";

// One FreeBodyLoadSubcase card: an equilibrated free-body subsystem. The grid point forces that have both an included
// grid point (nodeSetId) and an included element (elementSetId) or force type make up the loads of the subsystem;
// excludedForces leaves some types of force out.
//
// Record: FreeBodyLoadSubcase;names;nodeSetId;elementSetId;excludedForces;label
// In this library's numbering (field 1 is names): nodeSetId is field 2, elementSetId 3, excludedForces 4 and the label
// fields 9 to 16, the second line (the continuation line is optional). Fields 5 to 8 of the first line must be blank.
//
// A subsystem is named, not numbered (IdSpace::None, category Other): names is the key of the card and is what a
// FreeBodyLoad names in its FreeBodyLoadSubcase field; a name is kept as written and matched without regard to the
// case, and no reference resolves it. nodeSetId is required and names an IdList (the grid points whose forces are
// included); elementSetId is an IdList of elements and may be blank, and then no element contributes. Both are `Set`
// references (the sets of IdList, TypedIdList and their kin: the format says IdList only, and the library does not tell
// the kinds of set apart). excludedForces is kept in upper case, as written; a blank one excludes nothing.
struct FreeBodyLoadSubcaseCard
{
    std::string names;
    base::EntityId nodeSetId = 0;
    base::EntityId elementSetId = 0; // 0: blank
    std::string excludedForces;      // letters of FREE_BODY_EXCLUSION_LETTERS, possibly none
    std::string label;               // up to 64 characters, may be empty

    [[nodiscard]] bool operator==(const FreeBodyLoadSubcaseCard&) const noexcept = default;
};

} // namespace oor::model
