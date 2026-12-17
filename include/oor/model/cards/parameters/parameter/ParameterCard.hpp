#pragma once

#include <cstdint>
#include <string>

namespace oor::model
{

enum class ParameterKind : std::uint8_t
{
    Blank,   // Parameter NAME with no value
    Integer, // Parameter PostprocessingFile,-1
    Real,    // Parameter WeightToMass,0.00259
    Text,    // Parameter AutoSingularityConstr,Yes
    Complex  // Parameter name,real,imaginary (value1 and value2)
};

// One Parameter card: a named parameter of the analysis.
//
// Record: Parameter;parameterName;parameterValue;imaginaryValue
// The value is an integer, a real, a word, or (for the few complex parameters) a pair of reals.
struct ParameterCard
{
    std::string name;
    ParameterKind kind = ParameterKind::Blank;
    std::int32_t integerValue = 0;
    double realValue = 0.0;
    double imaginaryValue = 0.0;
    std::string textValue;
};

} // namespace oor::model
