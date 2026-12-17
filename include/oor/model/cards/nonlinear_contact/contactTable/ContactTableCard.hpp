#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactParameters.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One secondaryList / Primary set of a ContactTable: a touching (secondary) body, the parameters of the pair, and the
// bodies it touches (primary).
struct ContactTableGroup
{
    base::EntityId secondaryBodyId =
        0; // setSecondaryBodyId: the touching body; 0 when blank (SOL 700: every element of the model)
    std::vector<ContactParameter>
        params; // the named fields of the set (contactDistanceTolerance, frictionCoefficient, glueOption, ...)
    std::vector<base::EntityId> primaryBodies; // primaryBodyId1, primaryBodyId2, ...: the touched bodies

    [[nodiscard]] bool operator==(const ContactTableGroup&) const = default;
};

// One ContactTable card: the contact table of a load case, for general contact in SOLs 101 and 400 and in SOL 700, and
// (with the options of the glued contact) for the permanently glued contact of the other solutions. The three format
//  entries (the general table, its SOL 700 form and the glued option) have the same first line and the same
// lines for the fields they share, so one layout reads them all.
//
// Record: ContactTable;id;secondaryBodyId;primaryBodyId;setCount;secondaryContactOption;primaryContactOption;
//     <keyed sections>
//   Secondary;setSecondaryBodyId;contactDistanceTolerance;separationForce;frictionCoefficient;interferenceClosure;
//     glueOption;contactSearchOrder;stressFreeInitialContact;glueSeparationOption;nearContactDistance;
//     kineticFrictionCoefficient;frictionDecayCoefficient;contactMethod;adaptiveContactSurface;contactThickness;
//     thicknessOffset;penetrationLimit;penaltyScaleFactor;contactStartTime;contactEndTime;maxParametricCoordinate;
//     initialPenetrationAdjustment;ignoreInitialPenetration;automaticContact;contactSide;contactForceWeighting;
//     monitorDisplacement;monitorDisplacementValue;initialMonitor;contactDamping
//   Primary;<primaryBodies: primaryBodyIds>
//   FrictionAndBias;frictionStressLimit;contactToleranceBias;slidingVelocityThreshold;hardSoftRatio;
//     touchingBodyOptions;touchedBodyOptions
//   GlueBreak;glueBreakNormalStress;glueBreakShearStress;glueBreakNormalExponent;glueBreakShearExponent
//   SegmentContact;normalPenaltyFactor;augmentationDistance;tangentPenaltyFactor;stickSlip
//   HeatTransfer;contactHeatTransferCoefficient;nearContactConvectionCoefficient;
//     nearContactNaturalConvectionCoefficient;nearContactNaturalConvectionExponent;emissivity;
//     distanceDependentConvectionCoefficient;nearContactNonlinearConvectionCoefficient;
//     nearContactNonlinearConvectionExponent;glueHeatTransfer
// secondaryBodyId and primaryBodyId are the short form of one touching and one touched body (no continuation line
// then). A deck may also say SecondaryBody and PrimaryBody (or PrimaryBodies) for secondaryList and Primary (older
// names): they are read, and written as secondaryList and Primary.
struct ContactTableCard
{
    base::EntityId id = 0;              // referenced by ContactSelection; 0 is the load case 0
    base::EntityId secondaryBodyId = 0; // the touching body of the short form; 0 when blank
    base::EntityId primaryBodyId = 0;   // the touched body of the short form; 0 when blank
    std::int32_t setCount = 1;          // the number of sets (the format default is 1); 0: no continuation line
    std::int32_t secondaryContactOption = 0; // how the touching surfaces may contact (applies to every set)
    std::int32_t primaryContactOption = 0;   // the same for the touched surfaces
    std::vector<ContactTableGroup> groups;
};

} // namespace oor::model
