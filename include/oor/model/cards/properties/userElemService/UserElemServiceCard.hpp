#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace oor::model
{

// The kind of property a UserElemService extends (the propType field). The format names one: Bushing2DProp. The word
// table holds the neutral card names, as a record writes them.
enum class UserElemServicePropertyType : std::uint8_t
{
    Bushing2DProp
};

inline constexpr std::array<std::string_view, 1> USER_ELEM_SERVICE_PROPERTY_WORDS{"Bushing2DProp"};

// Whether the user element depends on the frequency (the dependence field): NoMassDependence (or blank) not, FreqList
// yes.
enum class UserElemServiceDependence : std::uint8_t
{
    Nominal,  // NoMassDependence, the default
    Frequency // FreqList
};

inline constexpr std::array<std::string_view, 2> USER_ELEM_SERVICE_DEPENDENCE_WORDS{"NoMassDependence", "Frequency"};

// The words that open the three sections of data of a UserElemService.
inline constexpr std::string_view USER_ELEM_SERVICE_INTEGER_WORD = "IntegerBlock";
inline constexpr std::string_view USER_ELEM_SERVICE_REAL_WORD = "RealBlock";
inline constexpr std::string_view USER_ELEM_SERVICE_CHARACTER_WORD = "TextBlock";

// One UserElemService card: the link between a Bushing2DProp and a user service (a routine the user supplies, called
// through the ServiceConnection statement of the File Management Section) that computes the stiffness, mass and
// damping of its elements. The card carries the data the routine is given besides the ones the property has.
//
// Record: UserElemService;id;propType;groupName;userRoutineName;dependence;nominalSpeed;<keyed sections>
//   IntegerBlock;<integers: integerData>
//   RealBlock;<reals: realData>
//   TextBlock;<words: textData>
// Each section begins on a line of its own with its word in the first field of the line; its data run over seven fields
// to a line, the first field of the lines after the first being blank. A section is left out when it has no data, and
// the sections may come in any order but each at most once.
//
// id is the ID of the Bushing2DProp the card extends (it must match an existing id); the card has an ID space of its
// own, one UserElemService per Bushing2DProp. propType is Bushing2DProp, the only property the format supports.
// groupName is the name the ServiceConnection statement gives the service (the two must match) and has no
// default. userRoutineName is the name of the user routine, truncated to eight characters; the format does not mark it
// required and the format asks for TiltingPadBearingProp only when the external bearing interface is used, so a blank
// one stays blank. dependence is NoMassDependence when blank. nominalSpeed is the nominal speed in cycles per second
// that a CBUSH2DA uses for its nominal stiffness, mass and damping; it has no default, so a blank one stays blank. A
// textData value cannot be one of the words IntegerBlock, RealBlock or TextBlock, which would start a section.
//
// The words are kept as the deck writes them: the groupName must match the File Management Section, the userRoutineName
// and the textData are for the user routine.
struct UserElemServiceCard
{
    base::EntityId id = 0; // unique among the UserElemService cards; the Bushing2DProp it extends
    UserElemServicePropertyType propType = UserElemServicePropertyType::Bushing2DProp;
    std::string groupName;
    std::string userRoutineName; // may be empty
    UserElemServiceDependence dependence = UserElemServiceDependence::Nominal;
    std::optional<double> nominalSpeed;
    std::vector<std::int32_t> integerData;
    std::vector<double> realData;
    std::vector<std::string> textData;

    [[nodiscard]] bool operator==(const UserElemServiceCard&) const noexcept = default;
};

} // namespace oor::model
