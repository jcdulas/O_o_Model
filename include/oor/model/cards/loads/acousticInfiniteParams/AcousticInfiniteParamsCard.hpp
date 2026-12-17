#pragma once

#include <cstdint>
#include <string>
#include <variant>
#include <vector>

namespace oor::model
{

// The value of a parameter, an integer or a real as the deck wrote it. A parameter that the catalogue says is real
// takes 1 as well as 1.0 (an integer is a real that is whole) and the card keeps what was written.
struct AcousticInfiniteParamsValue
{
    std::variant<std::int32_t, double> number = std::int32_t{0};

    [[nodiscard]] bool isInteger() const noexcept { return std::holds_alternative<std::int32_t>(number); }
    // The value as a real, whichever it was written as.
    [[nodiscard]] double asReal() const noexcept
    {
        return isInteger() ? static_cast<double>(std::get<std::int32_t>(number)) : std::get<double>(number);
    }

    [[nodiscard]] bool operator==(const AcousticInfiniteParamsValue&) const noexcept = default;
};

// A parameter and its value.
struct AcousticInfiniteParamsParameter
{
    std::string name;
    AcousticInfiniteParamsValue value;

    [[nodiscard]] bool operator==(const AcousticInfiniteParamsParameter&) const noexcept = default;
};

// One AcousticInfiniteParams card: values for the parameters of the acoustic conjugate infinite elements (the two that
// the format lists are in `AcousticInfiniteParamsCatalogue.hpp`: the geometric tolerance and the first
// identification number of the extra points EPTID1).
//
// Record: AcousticInfiniteParams;<parameters: parameterName;parameterValue>
// A pair is a name and a value in the next field. The format draws two pairs and no continuation, but it lists only two
// names, so the card keeps any number of pairs and reads a pair whose two fields are blank as padding. A name the
// catalogue does not list is kept with its value as written (a later release may add names); a listed name takes the
// values the catalogue gives it. Only one AcousticInfiniteParams entry is allowed in the Bulk Data (the table reports a
// second one, as for ConnectorSearchParams).
struct AcousticInfiniteParamsCard
{
    std::vector<AcousticInfiniteParamsParameter> parameters;
};

} // namespace oor::model
