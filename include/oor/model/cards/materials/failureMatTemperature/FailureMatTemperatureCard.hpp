#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <vector>

namespace oor::model
{

// One kind block of a FailureMatTemperature card: the variation of the failure properties of one criterion of the
// FailureMat. Each table is the ID of a TableMaterial (0 when blank: no variation).
struct FailureMatTemperatureBlock
{
    static constexpr std::size_t TABLES = 22;

    int kind = 12;     // the type of variation: 12 is the temperature
    int criterion = 0; // the criterion of the FailureMat (for reference only)
    // failurePropertyTableId(Xt) failurePropertyTableId(Xc) failurePropertyTableId(Yt) failurePropertyTableId(Yc)
    // failurePropertyTableId(Zt) failurePropertyTableId(Zc)  failurePropertyTableId(Sxy) failurePropertyTableId(Syz)
    // failurePropertyTableId(Szx) failurePropertyTableId(Find) failurePropertyTableId(Fxy) failurePropertyTableId(Fyz)
    // failurePropertyTableId(Fzx) failurePropertyTableId(Ext) failurePropertyTableId(Exc) failurePropertyTableId(Eyt)
    // failurePropertyTableId(Eyc) failurePropertyTableId(Ezt) failurePropertyTableId(Ezc) failurePropertyTableId(Gxy)
    // failurePropertyTableId(Gyz) failurePropertyTableId(Gzx)
    std::array<base::EntityId, TABLES> tables{};
};

// One FailureMatTemperature card: the variation (with the temperature) of the failure properties of the FailureMat with
// the same ID (SOL 400).
//
// Record: FailureMatTemperature;id;bondShearAllowableTableId;<blocks: kind;criterion;failurePropertyTableId1;
//     failurePropertyTableId2;failurePropertyTableId3;failurePropertyTableId4;failurePropertyTableId5;
//     failurePropertyTableId6;failurePropertyTableId7;failurePropertyTableId8;failurePropertyTableId9;
//     failurePropertyTableId10;failurePropertyTableId11;failurePropertyTableId12;failurePropertyTableId13;
//     failurePropertyTableId14;failurePropertyTableId15;failurePropertyTableId16;failurePropertyTableId17;
//     failurePropertyTableId18;failurePropertyTableId19;failurePropertyTableId20;failurePropertyTableId21;
//     failurePropertyTableId22>
// failurePropertyTableId(bondAllowable) is the variation of the allowable shear stress of the bonding material between
// layers. kind is 12, the temperature, and criterion the criterion of the FailureMat that the block belongs to (for
// reference only). The 22 tables of a block are kept in `tables` in that order. id is the ID of the FailureMat, which
// is the ID of the material it extends.
struct FailureMatTemperatureCard
{
    base::EntityId id = 0; // the FailureMat (the material) that the card extends
    base::EntityId bondShearAllowableTableId = 0;
    std::vector<FailureMatTemperatureBlock> blocks;
};

} // namespace oor::model
