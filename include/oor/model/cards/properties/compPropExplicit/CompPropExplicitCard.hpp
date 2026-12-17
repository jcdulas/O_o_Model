#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace oor::model
{

// The enumerators of this file are numbered in the order of the array of words that follows each, so the position of a
// word is the value of its enumerator (`keywordText` and `parseKeyword` of explicit/ExplicitSupport.hpp).

// The reference surface of the laminate (referenceSurface).
enum class CompPropExplicitReference : std::uint8_t
{
    Top,    // Top
    Middle, // MidSurface (the default)
    Bottom  // Bottom
};

inline constexpr std::array<std::string_view, 3> COMP_PROP_EXPLICIT_REFERENCE_WORDS{"Top", "MidSurface", "Bottom"};

// The directions in which the stresses and strains are given (stressDefinition).
enum class CompPropExplicitStressDefinition : std::uint8_t
{
    Fiber,  // Fiber (the default): the fibre and matrix directions
    Element // Elements: the element coordinate system
};

inline constexpr std::array<std::string_view, 2> COMP_PROP_EXPLICIT_STRESS_DEFINITION_WORDS{"Fiber", "Elements"};

// The fields skipFiberTimeStep, strainOutput and spinCorrection hold Yes or No; each has a default of its own.
enum class CompPropExplicitYesNo : std::uint8_t
{
    No,
    Yes
};

inline constexpr std::array<std::string_view, 2> COMP_PROP_EXPLICIT_YES_NO_WORDS{"No", "Yes"};

// One CompPropExplicit card (SOL 700 only): the additional data of a CompProp, with the options of the explicit shell
// elements. The card extends the CompProp of the same number, so its ID space is its own (one CompPropExplicit per
// CompProp) and its id is a reference to a property.
//
// Record: CompPropExplicit;id;formulation;shearFactor;referenceSurface;stressDefinition;skipFiberTimeStep;
//     strainOutput;laminationTheory;spinCorrection
// The format names the eighth field both CLT and laminationTheory: the card uses laminationTheory. formulation is the
// element formulation. The format lists no word for it (it only gives the defaults: KeyHoff for a ShellQuad4,
// C0Triangle for a ShellTria3, which depend on the element and stay blank), and BelytschkoLinTsay is a common value:
// the words of the same field of the ShellPropNodal are HughesLiu, BelytschkoLinTsay, KeyHoff, C0Triangle, Membrane and
// Dummy, but since the format does not say that they are the set of this card, formulation is kept as a word of at most
// eight characters and no word is refused. shearFactor is not negative (0.83333 when blank) and is ignored by the
// classical lamination theory (laminationTheory = 1). laminationTheory is 0 (the integration technique, the default) or
// 1 (the classical lamination theory): the format asks for a positive integer and lists the values 0 and 1. The format
// has spinCorrection on by default and gives the default No in the description of the field: the card follows the
// description.
struct CompPropExplicitCard
{
    static constexpr double DEFAULT_SHEAR_FACTOR = 0.83333;

    base::EntityId id = 0;   // the CompProp that the card extends
    std::string formulation; // blank (empty): the formulation depends on the element
    double shearFactor = DEFAULT_SHEAR_FACTOR;
    CompPropExplicitReference referenceSurface = CompPropExplicitReference::Middle;
    CompPropExplicitStressDefinition stressDefinition = CompPropExplicitStressDefinition::Fiber;
    CompPropExplicitYesNo skipFiberTimeStep =
        CompPropExplicitYesNo::No; // Yes: skip the one-dimensional failure modes in the time step
    CompPropExplicitYesNo strainOutput = CompPropExplicitYesNo::Yes; // No: no strain is kept in memory
    std::int32_t laminationTheory = 0;
    CompPropExplicitYesNo spinCorrection = CompPropExplicitYesNo::No;
};

} // namespace oor::model
