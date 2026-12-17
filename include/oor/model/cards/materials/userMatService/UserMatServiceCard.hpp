#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One UserMatService card: the user defined service or subroutine of a material of SOL 400 (the file management
// statement ServiceConnection names the group).
//
// Record: UserMatService;id;materialCardType;groupName;userRoutineName;<keyed sections>
//   IntegerBlock;<integers: integerData>
//   RealBlock;<reals: realData>
//   TextBlock;<texts: textData>
// The blocks may come in any order and each at most once; the card is written with IntegerBlock, RealBlock and
// TextBlock in that order. id is the ID of the material the subroutine serves (a reference to a material),
// materialCardType the name of the card of that material (IsoMat, ElastoPlasticMat, HyperelasticMat,
// OrthoMat3DNonlinear, UserMat, ViscoElasticMat, ViscoPlasticMat, FailureMat or CohesiveMat), groupName the group name
// of the ServiceConnection statement and userRoutineName the subroutine name (8 characters at most).
// thermalExpansion textData<i> is never the word IntegerBlock, RealBlock or TextBlock.
struct UserMatServiceCard
{
    base::EntityId id = 0; // the material that the card serves
    std::string materialCardType;
    std::string groupName;
    std::string userRoutineName;
    std::vector<int> integers;
    std::vector<double> reals;
    std::vector<std::string> words;
};

} // namespace oor::model
