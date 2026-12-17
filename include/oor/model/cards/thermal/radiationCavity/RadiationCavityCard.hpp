#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

// One RadiationCavity card: the characteristics of one radiation enclosure (cavity).
//
// Record: RadiationCavity;id;ambientElemId;shadowing;scaleFactor;viewFactorOutput;viewFactorMethod;
//     subdivisionAreaRatio;componentCount;<pairSets: pairSetId>
// ambientElemId is the ambient surface element (0 when blank); shadowing is Yes (blank) or No; scaleFactor is 0.0 when
// blank; viewFactorOutput is 0 to 5 or absent (a blank viewFactorOutput is not 0); viewFactorMethod is
// FiniteDifferenceMethod, Contour or empty (the program chooses); subdivisionAreaRatio is 0.1 when blank (the format)
// and componentCount is 32. The pairSetId pairs name IdList cards that group the faces into the surfaces of the global
// view factors: up to 30 pairs, so `sets` has an even number of IDs.
struct RadiationCavityCard
{
    base::EntityId id = 0;
    base::EntityId ambientElemId = 0;
    std::string shadowing = "Yes";
    double scaleFactor = 0.0;
    std::optional<int> viewFactorOutput;
    std::string viewFactorMethod; // "" when blank
    double subdivisionAreaRatio = 0.1;
    int componentCount = 32;
    std::vector<base::EntityId> sets;
};

} // namespace oor::model
