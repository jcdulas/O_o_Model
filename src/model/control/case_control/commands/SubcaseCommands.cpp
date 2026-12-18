#include "oor/model/control/case_control/commands/CommandFamilies.hpp"

namespace oor::model
{

// format "Subcase Definition": the commands that open a subcase or an output block, and the ones that
// belong to the structure of the section rather than to a subcase.
void defineSubcaseCommands(CommandCatalogue& commands)
{
    commands.subcaseHeader("SubcaseStart", SubcaseKind::Subcase);
    commands.subcaseHeader("SubcaseCombination", SubcaseKind::SubcaseCombination);
    commands.subcaseHeader("SymmetrySubcase", SubcaseKind::SymmetrySubcase);
    commands.subcaseHeader("SymmetryCombination", SubcaseKind::SymmetryCombination);
    commands.subcaseHeader("RepeatSubcase", SubcaseKind::RepeatSubcase);
    commands.subcaseHeader("StepStart", SubcaseKind::Step);
    commands.subcaseHeader("SubstepStart", SubcaseKind::Substep);
    // the format of AuxiliaryCase (SOL 200): the Case Control of an auxiliary model starts here, after the primary one,
    // and runs to the next AuxiliaryCase or [model]; it has no number.
    commands.subcaseHeader("AuxiliaryCase", SubcaseKind::AuxiliaryCase);

    // format: SubcaseCombinationFactors belongs to a SubcaseCombination and SymmetryCombinationFactors to a
    // SymmetryCombination; they give the coefficients of the combination. They are commands of the subcase, not subcase
    // kinds of their own.
    commands.realList("SubcaseCombinationFactors");
    commands.realList("SubcaseCombinationFactors1");
    commands.realList("SymmetryCombinationFactors");

    commands.integer("ModeRepetition");
    commands.flag("MasterSubcase");

    // SetDefinition n = members, SubcaseParameter NAME,value and the output blocks have a structure of their own
    // (sets, parameters, blocks).
    commands.setDefinition("SetDefinition");
    commands.parameter("SubcaseParameter");
    commands.blockHeader("OutputBlock", "");
    commands.blockHeader("SetsBlock", "Postprocessing"); // SetsBlock Definition opens the grid point stress block
}

} // namespace oor::model
