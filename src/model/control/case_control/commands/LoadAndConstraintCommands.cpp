#include "oor/model/control/case_control/commands/CommandFamilies.hpp"

namespace oor::model
{

// format "Data Selection": static and dynamic loads, constraints, thermal fields, static solution conditions.
void defineLoadAndConstraintCommands(CommandCatalogue& commands)
{
    // Static and dynamic load selection. DeformationLoadSelection, LoadSequenceSelection and NonlinearLoadSelection
    // select typed cards: the AxialDeformationLoad set, the StaticLoadSequence set (a StaticLoadSequence is a card of
    // the Load category) and the NonlinearTableLoad, NonlinearProductLoad, NonlinearPositivePowerLoad,
    // NonlinearNegativePowerLoad set (the DynamicLoad category).
    commands.integer("DeformationLoadSelection").refersTo(ReferenceTarget::LoadCombinationSet);
    commands
        .integer("SuperelementLoadCombinationSelection")
        // a SuperelementLoadCombination (category Load), selected by its id
        .refersTo(ReferenceTarget::LoadCombinationSet);
    commands.integer("StaticLoadSelection").refersTo(ReferenceTarget::LoadCombinationSet);
    commands.text("LoadNameText");
    commands.integer("DynamicLoadSelection").refersTo(ReferenceTarget::DynamicLoadSet);
    commands.integer("LoadSequenceSelection").refersTo(ReferenceTarget::LoadCombinationSet);
    commands.integer("NonlinearLoadSelection").refersTo(ReferenceTarget::DynamicLoadSet);
    commands.keyword("AxisymmetricBoundary");

    // Constraint selection. AutoSingularityConstrSelection(ComputeWithoutPrint) = Yes keeps its option in the entry's
    // options.
    commands.keyword("AutoSingularityConstrSelection");
    commands.integer("BoundaryConditionSelection");
    commands.keyword("DihedralSymmetry");
    commands.integer("MultiPointConstrSelection").refersTo(ReferenceTarget::ConstraintSet);
    commands.integer("SinglePointConstrSelection").refersTo(ReferenceTarget::ConstraintSet);
    // the id of the FreeBodySupportSet cards
    commands.integer("FreeBodySupportSelection").refersTo(ReferenceTarget::ConstraintSet);

    // Static solution conditions (the FreeBodySupportSet of a deck may be written FreeBodySupport: the abbreviation
    // rule covers it).
    // StaticSubcaseSelection names the static subcase whose state stiffens the structure: alone or with the variant
    // Buckling, the load that a buckling analysis multiplies; with Preload, a state that stays constant.
    commands.integer("StaticSubcaseSelection").variant("Buckling").variant("Preload");

    // format: TemperatureSelection(InitialTemperature), (TemperatureLoadPart), (MaterialTemperature) and
    // (BothLoadAndInitial) select a temperature set for different uses: each is an attribute of its own. All of them
    // name a set of NodeTemperatureLoad cards.
    commands.integer("TemperatureSelection")
        .variant("InitialTemperature")
        .variant("TemperatureLoadPart")
        .variant("MaterialTemperature")
        .variant("BothLoadAndInitial")
        .refersTo(ReferenceTarget::LoadCombinationSet);
    commands.integer("StructuralTemperatureSelection");
}

} // namespace oor::model
