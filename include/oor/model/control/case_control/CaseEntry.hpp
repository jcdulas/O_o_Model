#pragma once

#include "oor/model/control/case_control/CaseSet.hpp"
#include "oor/model/control/case_control/CaseValue.hpp"

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace oor::model
{

enum class EntryKind : std::uint8_t
{
    Command,      // a valued command or a flag: SinglePointConstrSelection = 1, TitleText = a plate, PlotSuperelements
                  // 0,1,2, a plot command
    Output,       // an output request: DisplacementOutput(PlotOnly,SortByPoint,RealPart) = All
    Set,          // SetDefinition 10 = 1 Through 5, 9
    Param,        // SubcaseParameter PostprocessingFile,-1
    Header,       // SubcaseStart 1, StepStart 2: the line that opens a subcase or a step
    OutputBlock,  // OutputBlock(PlotOnly), OutputBlock(PostprocessingOutput), OutputBlock(XyPlotRequest): the line that
                  // opens a block of plot commands
    Raw,          // opaque command text, omitted by the model writer
    Comment,      // comment lines with no command after them (the end of a section)
    IncludeBegin, // an IncludeFile statement: the statements of the included file follow
    IncludeEnd    // the end of the included file
};

inline constexpr std::string_view SET_COMMAND = "SetDefinition";          // SetDefinition n = members
inline constexpr std::string_view PARAMETER_COMMAND = "SubcaseParameter"; // SubcaseParameter NAME,value
inline constexpr std::string_view OUTPUT_BLOCK_COMMAND =
    "OutputBlock"; // OutputBlock(PlotOnly), OutputBlock(PostprocessingOutput), OutputBlock(XyPlotRequest)
inline constexpr std::string_view SETS_BLOCK_COMMAND = "SetsBlock"; // SetsBlock Definition
// The neutral names of the commands that select the constraint sets (SinglePointConstrSelection,
// MultiPointConstrSelection) and the static loads (StaticLoadSelection).
inline constexpr std::string_view SINGLE_POINT_CONSTR_SELECTION = "SinglePointConstrSelection";
inline constexpr std::string_view MULTI_POINT_CONSTR_SELECTION = "MultiPointConstrSelection";
inline constexpr std::string_view LOAD_SELECTION = "StaticLoadSelection";

// One typed statement of the Case Control section. The writer emits a canonical model record from its members.
// Attached comments remain with the statement; `original` does not control serialization.
struct CaseEntry
{
    EntryKind kind = EntryKind::Command;
    // The key of the entry in its CaseControl: unique, never reused, what Python handles hold.
    std::uint32_t key = 0;

    std::string name;
    // The option variant that is part of the command's identity, by its neutral name: "InitialTemperature" for
    // TemperatureSelection(InitialTemperature) = 1. A Param has the name of the parameter here (its neutral name:
    // "PostprocessingFile"). An OutputBlock has the kind of its block, as the deck writes it: PlotDraw,
    // PostprocessingOutput or XyPlotRequest.
    std::string variant;
    std::vector<std::string> options;
    // Command and Param: the value. Output: the selection (Keyword All or None, or Integer set ID, or
    // None).
    CaseValue value;
    // Set and Header: the number after the command (SetDefinition 10, SubcaseStart 3).
    std::int64_t number = 0;
    // Set: the members.
    CaseSet set;

    // Comment text before the statement, joined with newlines without leading # characters.
    std::string leadingComments;
    // Optional comment text emitted with the record, without a leading #.
    std::string trailingComment;
    // Optional source text retained in memory; model output is generated from the typed members.
    std::string original;
    // Raw, Comment, IncludeBegin: the text (lines joined with newlines).
    std::string text;
    // IncludeBegin: the index of the file that is opened (Model::files).
    std::uint32_t includedFileIndex = 0;

    [[nodiscard]] bool isCommandLike() const noexcept
    {
        return kind == EntryKind::Command || kind == EntryKind::Output;
    }
};

} // namespace oor::model
