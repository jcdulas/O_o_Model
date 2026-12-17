#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// harmonicType: the component of a harmonic a CyclicHarmonicLoad load is on (cosine Cosine, sine scaleFactor, and the
// starred forms of a dihedral model), or the gravity and rotational loads that generate their own harmonics. Blank
// applies the load to every type.
enum class HarmonicType : std::uint8_t
{
    All, // blank
    C,
    S,
    CStar,
    SStar,
    GravityLoad,
    RotationalForceLoad
};

// One CyclicHarmonicLoad card: the harmonic coefficients of a static or dynamic load of a cyclic symmetry model.
//
// Record: CyclicHarmonicLoad;id;scaleFactor;harmonicId;harmonicType;scaleFactor1;loadSetId1;scaleFactor2;loadSetId2
// The load of component harmonicType of harmonic harmonicId is scaleFactor times (scaleFactor1 times the load set
// loadSetId1 plus scaleFactor2 times the load set loadSetId2). With harmonicType GravityLoad or RotationalForceLoad the
// harmonicId is ignored and scaleFactor2 and loadSetId2 must be blank. The second pair is optional (l2 is 0 and s2 0.0
// when it is not there). scaleFactor must not be zero, nor scaleFactor1 and scaleFactor2 both.
struct CyclicHarmonicLoadCard
{
    static constexpr std::int32_t NO_HARMONIC = -1; // a blank harmonicId (the harmonic 0 is a harmonic)

    base::EntityId id = 0;
    double scaleFactor = 0.0;
    std::int32_t harmonicId = NO_HARMONIC;
    HarmonicType harmonicType = HarmonicType::All;
    double scaleFactor1 = 0.0;
    base::EntityId loadSetId1 = 0;
    double scaleFactor2 = 0.0;
    base::EntityId loadSetId2 = 0;

    [[nodiscard]] bool hasSecond() const noexcept { return loadSetId2 != 0; }
};

} // namespace oor::model
