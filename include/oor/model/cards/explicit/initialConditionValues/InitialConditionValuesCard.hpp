#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/explicit/InitialVariables.hpp"

#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

namespace oor::model
{

// method (field 2): how the values of the list are read. A blank method is Normal.
enum class InitialConditionValuesMethod : std::uint8_t
{
    Normal, // the values are numbers
    Radial  // the values are the TableDynamic that hold the radial profiles (the map of a 1-D spherical solution)
};
inline constexpr std::array<std::string_view, 2> INITIAL_CONDITION_VALUES_METHOD_WORDS{"Normal", "Radial"};

// One InitialConditionValues card (SOL 700): the initial values of an Eulerian region, a list of variables and the
// value each starts with. An InitialConditionRegion names it (its second id). No other entry of the format
// has this name.
//
// Record: InitialConditionValues;id;method;<variables: variableName;variableValue>
// (method may be blank, and the pairs go on from the first field of the continuation line). id is the number of the
// card, unique among the InitialConditionValues cards. The variables are those of InitialElemValues; a name that is not
// one of them is kept as written, as for an InitialElemValues.
//
// method = Radial maps the result of a spherical symmetric 1-D solution onto the 3-D mesh: the values are then the IDs
// of the TableDynamic that give the variable against the distance from the centre. SpecificInternalEnergy and Density
// need a table, so does the radial velocity RadialVelocity, and the centre of the sphere may be moved with CenterX,
// CenterY and CenterZ, which are numbers (InitialVariables.hpp says which names stay numbers). A blank field ends the
// list, as in an InitialElemValues.
struct InitialConditionValuesCard
{
    base::EntityId id = 0; // the number of the card, which an InitialConditionRegion names
    InitialConditionValuesMethod method = InitialConditionValuesMethod::Normal;
    std::vector<InitialVariable> variables;

    // How the values of the list are read, from the method.
    [[nodiscard]] InitialValueMode valueMode() const noexcept
    {
        return method == InitialConditionValuesMethod::Radial ? InitialValueMode::RadialProfiles
                                                              : InitialValueMode::Numbers;
    }
};

} // namespace oor::model
