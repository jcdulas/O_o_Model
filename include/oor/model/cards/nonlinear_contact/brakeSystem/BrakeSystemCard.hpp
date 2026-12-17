#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/BrakeKeywords.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace oor::model
{

// One brake system (a disk) of a BrakeSystem: the two contact bodies that rub, the motion of each, and the property of
// the system.
struct BrakeSystemDisk
{
    std::string name;                  // Disk_i: the name of the brake system, one to eight characters
    base::EntityId firstBodyId = 0;    // firstBodyId: the ContactBodyWithParams of the first body
    base::EntityId secondBodyId = 0;   // secondBodyId: the ContactBodyWithParams of the second body
    base::EntityId firstMotionId = 0;  // firstMotionId: the BrakeMotion defined for the first body
    base::EntityId secondMotionId =
        0; // secondMotionId: the BrakeMotion of the second body; stored resolved (firstMotionId when blank)
    base::EntityId brakePropId = 0;    // BProp_ID: the BrakeProp that defines the property of the system

    [[nodiscard]] bool operator==(const BrakeSystemDisk&) const noexcept = default;
};

// One BrakeSystem card (SOL 400): the data of a brake system for brake squeal calculations with one wheel or several,
// on one axis or several.
//
// Record: BrakeSystem;id;loadFactor;frictionVectorMode;squealOnly;slidingContactOption;<disks: diskName;firstBodyId;
//     secondBodyId;firstMotionId;secondMotionId;brakePropId>
// ID is the number that a Case Control BrakeSqueal selects (it is the ID of a BrakeSqueal card too: the two cards share
// the number space of that command, so a BrakeSqueal and a BrakeSystem must not have the same ID:
// `contact.brake-squeal-id-repeated`). loadFactor is the load factor (or time) of the brake squeal analysis (real,
// default 0.0); squealOnly is Yes (default) or No; frictionVectorMode is 0 (default: the friction vector of the primary
// body has the direction of that of the nodes of the secondary body) or 1 (tangential); slidingContactOption is 0
// (default: sliding contact for the disk and pad pairs) or 1 (general static contact). A disk line has the name and the
// five IDs; firstBodyId, secondBodyId, firstMotionId and BProp_ID are required, and a blank secondMotionId is
// firstMotionId (the format), so it is stored resolved and always written. The format does not require a disk line (the
// first line may stand alone: the entry of a module can leave them to the ModuleBrakeSystem), and the sample of the
// format has two.
//
// approachAngularVelocity firstBodyId and a secondBodyId are bodies of the model (`ContactBody`; the format says
// ContactBodyWithParams, which the check `contact.brake-body-kind` verifies), the MT ids name BrakeMotion cards
// (`BrakeMotion`) and BProp_ID a BrakeProp (`BrakeProperty`).
struct BrakeSystemCard
{
    base::EntityId id = 0;
    double loadFactor = 0.0;
    std::int32_t frictionVectorMode = 0;
    BrakeSquealOnly squealOnly = BrakeSquealOnly::Yes;
    std::int32_t slidingContactOption = 0;
    std::vector<BrakeSystemDisk> disks;

    [[nodiscard]] bool operator==(const BrakeSystemCard&) const noexcept = default;
};

} // namespace oor::model
