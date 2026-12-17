#include "oor/model/control/case_control/commands/CommandFamilies.hpp"

namespace oor::model
{

// format, the commands of design optimisation (SOL 200) and of adaptive meshing.
void defineOptimisationCommands(CommandCatalogue& commands)
{
    // a DesignConstr or DesignConstrUnion set
    commands.integer("GlobalDesignConstrSelection").refersTo(ReferenceTarget::DesignConstraintSet);
    commands.text("DesignModelName");
    commands.integer("DesignObjectiveSelection")
        .variant("MinimumObjective")
        .variant("MaximumObjective")
        .refersTo(
            ReferenceTarget::DesignResponse); // DesignObjectiveSelection(MinimumObjective) = n minimises the response n
    commands.integer("SubcaseDesignConstrSelection").refersTo(ReferenceTarget::DesignConstraintSet);
    commands.integer("DesignVarSelection");
    commands.integer("DesignResponseSpanSelection");
    commands.output(
        "DesignSensitivityOutput"); // DesignSensitivityOutput(Formatted,Export,OutputEnd=SensitivityOnly) = All
    // an AdaptiveRefineControl entry
    commands.integer("MeshAdaptivitySelection").refersTo(ReferenceTarget::AdaptivitySet);
}

} // namespace oor::model
