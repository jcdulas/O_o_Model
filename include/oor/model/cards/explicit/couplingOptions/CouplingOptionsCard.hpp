#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/ExplicitSupport.hpp"

namespace oor::model
{

// factorSource and factor of a CouplingOptions (fields 4 and 5): the format lists the constant interaction factor
// only; a blank factor is 1.0.
inline constexpr SourcedValueLayout COUPLING_OPTIONS_FACTOR_LAYOUT{
    4, 5, "factorSource", "factor", sourceBit(ValueSource::Constant), ValueSource::Constant, 1.0};

// coverPressureSource and coverPressure (fields 9 and 10, the first two cells of the continuation line): the pressure
// from the covered side is a constant or a table of time (a TableDynamic); a blank coverPressure is 0.0, no pressure.
inline constexpr SourcedValueLayout COUPLING_OPTIONS_COVER_PRESSURE_LAYOUT{
    9,
    10,
    "coverPressureSource",
    "coverPressure",
    static_cast<std::uint8_t>(sourceBit(ValueSource::Constant) | sourceBit(ValueSource::Table)),
    ValueSource::Constant,
    0.0};

// One CouplingOptions card (SOL 700): special options of one part of the coupling surface of an EulerLagrangeCoupling:
// the factor that scales the Eulerian pressure acting on it and a pressure load from the covered side.
//
// Record: CouplingOptions;id;setId;subsurfaceId;factorSource;factor;coverPressureSource;coverPressure
// id numbers the card, setId is the number of the set of CouplingOptions cards that an EulerLagrangeCoupling names in
// its setId field (the cards of a set share it, so it is the ID the model files the card under, a set ID:
// IdSpace::Group). subsurfaceId names the ContactElemSurface, ContactBoxRegion, ContactPropertyRegion,
// ContactMaterialRegion or ContactSegment, a part of the surface of the EulerLagrangeCoupling, that the options apply
// to; 0 or blank means the whole surface.
struct CouplingOptionsCard
{
    base::EntityId id = 0;           // the number of the card
    base::EntityId setId = 0;        // the number of the set, which an EulerLagrangeCoupling names
    base::EntityId subsurfaceId = 0; // a part of the coupling surface, 0 for the whole of it
    SourcedValue factor{ValueSource::Constant, 1.0, 0};
    SourcedValue coverPressure{ValueSource::Constant, 0.0, 0};
};

} // namespace oor::model
