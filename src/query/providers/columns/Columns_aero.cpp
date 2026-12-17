// The stored columns of the cards of the family "aero", for the query engine (ColumnExport.hpp).
// One block a card type: its type index, then a getter a column.

#include "oor/base/text/TextUtilities.hpp"
#include "oor/model/cards/aero/aeroBeamSpline/AeroBeamSplineTable.hpp"
#include "oor/model/cards/aero/aeroBeamSplineBoxList/AeroBeamSplineBoxListTable.hpp"
#include "oor/model/cards/aero/aeroBody/AeroBodyTable.hpp"
#include "oor/model/cards/aero/aeroBodyProp/AeroBodyPropTable.hpp"
#include "oor/model/cards/aero/aeroBoxList/AeroBoxListTable.hpp"
#include "oor/model/cards/aero/aeroComponent/AeroComponentTable.hpp"
#include "oor/model/cards/aero/aeroComponentUnion/AeroComponentUnionTable.hpp"
#include "oor/model/cards/aero/aeroControlSchedule/AeroControlScheduleTable.hpp"
#include "oor/model/cards/aero/aeroControlSurface/AeroControlSurfaceTable.hpp"
#include "oor/model/cards/aero/aeroControlSurfaceNodes/AeroControlSurfaceNodesTable.hpp"
#include "oor/model/cards/aero/aeroControlVector/AeroControlVectorTable.hpp"
#include "oor/model/cards/aero/aeroController/AeroControllerTable.hpp"
#include "oor/model/cards/aero/aeroDivergence/AeroDivergenceTable.hpp"
#include "oor/model/cards/aero/aeroDownwash/AeroDownwashTable.hpp"
#include "oor/model/cards/aero/aeroFactorList/AeroFactorListTable.hpp"
#include "oor/model/cards/aero/aeroFiniteBeamSpline/AeroFiniteBeamSplineTable.hpp"
#include "oor/model/cards/aero/aeroFiniteSurfaceSpline/AeroFiniteSurfaceSplineTable.hpp"
#include "oor/model/cards/aero/aeroFlutter/AeroFlutterTable.hpp"
#include "oor/model/cards/aero/aeroFlutterFactors/AeroFlutterFactorsTable.hpp"
#include "oor/model/cards/aero/aeroForceVector/AeroForceVectorTable.hpp"
#include "oor/model/cards/aero/aeroGust/AeroGustTable.hpp"
#include "oor/model/cards/aero/aeroLabelList/AeroLabelListTable.hpp"
#include "oor/model/cards/aero/aeroLiftingPanel/AeroLiftingPanelTable.hpp"
#include "oor/model/cards/aero/aeroLiftingPanelProp/AeroLiftingPanelPropTable.hpp"
#include "oor/model/cards/aero/aeroMachBoxPanel/AeroMachBoxPanelTable.hpp"
#include "oor/model/cards/aero/aeroMachBoxProp/AeroMachBoxPropTable.hpp"
#include "oor/model/cards/aero/aeroMachFreqPairs/AeroMachFreqPairsTable.hpp"
#include "oor/model/cards/aero/aeroMachFreqTable/AeroMachFreqTableTable.hpp"
#include "oor/model/cards/aero/aeroNode/AeroNodeTable.hpp"
#include "oor/model/cards/aero/aeroNodeScale/AeroNodeScaleTable.hpp"
#include "oor/model/cards/aero/aeroPistonPanel/AeroPistonPanelTable.hpp"
#include "oor/model/cards/aero/aeroPistonProp/AeroPistonPropTable.hpp"
#include "oor/model/cards/aero/aeroPressureVector/AeroPressureVectorTable.hpp"
#include "oor/model/cards/aero/aeroQuad4/AeroQuad4Table.hpp"
#include "oor/model/cards/aero/aeroRigidSpline/AeroRigidSplineTable.hpp"
#include "oor/model/cards/aero/aeroRigidTrimVariable/AeroRigidTrimVariableTable.hpp"
#include "oor/model/cards/aero/aeroSplineCurveBlend/AeroSplineCurveBlendTable.hpp"
#include "oor/model/cards/aero/aeroSplineEquation/AeroSplineEquationTable.hpp"
#include "oor/model/cards/aero/aeroSplineRelaxation/AeroSplineRelaxationTable.hpp"
#include "oor/model/cards/aero/aeroSplineStripBlend/AeroSplineStripBlendTable.hpp"
#include "oor/model/cards/aero/aeroStaticParams/AeroStaticParamsTable.hpp"
#include "oor/model/cards/aero/aeroStripPanel/AeroStripPanelTable.hpp"
#include "oor/model/cards/aero/aeroStripProp/AeroStripPropTable.hpp"
#include "oor/model/cards/aero/aeroSurfaceSpline/AeroSurfaceSplineTable.hpp"
#include "oor/model/cards/aero/aeroSurfaceSplineBoxList/AeroSurfaceSplineBoxListTable.hpp"
#include "oor/model/cards/aero/aeroTria3/AeroTria3Table.hpp"
#include "oor/model/cards/aero/aeroTrim/AeroTrimTable.hpp"
#include "oor/model/cards/aero/aeroTrim2/AeroTrim2Table.hpp"
#include "oor/model/cards/aero/aeroTrimLink/AeroTrimLinkTable.hpp"
#include "oor/model/cards/aero/aeroUnsteadyParams/AeroUnsteadyParamsTable.hpp"
#include "oor/model/cards/aero/aeroUserSpline/AeroUserSplineTable.hpp"
#include "oor/model/cards/aero/trimmedMaterialMatrices/TrimmedMaterialMatricesTable.hpp"
#include "oor/query/providers/ColumnExport.hpp"

namespace oor::query::column_export
{

void registerAeroColumns(StoredColumnCatalogue& catalogue)
{
    {
        using model::TrimmedMaterialMatricesTable;
        const std::uint16_t type = model::typeIndexOf<TrimmedMaterialMatricesTable>();
        registerColumn(
            catalogue, type, "name", [](const auto& model)
            { return exportTextColumn(model->template table<TrimmedMaterialMatricesTable>().nameColumn()); });
    }
    {
        using model::AeroComponentCard;
        using model::AeroComponentTable;
        const std::uint16_t type = model::typeIndexOf<AeroComponentTable>();
        registerColumn(catalogue, type, "name", [](const auto& model)
                       { return exportTextColumn(model->template table<AeroComponentTable>().nameColumn()); });
        registerColumn(catalogue, type, "listKind",
                       [](const auto& model)
                       {
                           // The neutral card name of the list kind (AeroBoxList or IdList).
                           return exportCardValues(
                               model->template table<AeroComponentTable>(),
                               [](const model::AeroComponentCard& card)
                               {
                                   return std::string(
                                       model::AERO_COMPONENT_LIST_TYPE_WORDS[static_cast<std::size_t>(card.listKind)]);
                               });
                       });
        registerColumn(catalogue, type, "ids",
                       [](const auto& model)
                       {
                           return exportCardLists(model->template table<AeroComponentTable>(),
                                                  [](const model::AeroComponentCard& card) { return card.ids; });
                       });
    }
    {
        using model::AeroComponentUnionTable;
        const std::uint16_t type = model::typeIndexOf<AeroComponentUnionTable>();
        registerColumn(catalogue, type, "name", [](const auto& model)
                       { return exportTextColumn(model->template table<AeroComponentUnionTable>().nameColumn()); });
        registerColumn(catalogue, type, "labels",
                       [](const auto& model)
                       {
                           auto& table = model->template table<AeroComponentUnionTable>();
                           std::vector<std::vector<std::string>> labels;
                           for (std::uint32_t row = 0; row < table.rows().rowCount(); ++row)
                               labels.push_back(table.card(row).labels);
                           return exportTextListColumn(labels);
                       });
    }
    {
        using model::AeroDownwashTable;
        const std::uint16_t type = model::typeIndexOf<AeroDownwashTable>();
        registerColumn(catalogue, type, "controlVectorId", [](const auto& model)
                       { return exportColumn(model->template table<AeroDownwashTable>().controlVectorIdColumn()); });
        // The fields of the card: the Mach number and the symmetries the vector is given for, and where it is.
        registerColumn(catalogue, type, "machNumber",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroDownwashTable>(),
                                                   [](const model::AeroDownwashCard& card) { return card.machNumber; });
                       });
        registerColumn(catalogue, type, "symmetricXz",
                       [](const auto& model)
                       {
                           return exportCardValues(
                               model->template table<AeroDownwashTable>(), [](const model::AeroDownwashCard& card)
                               {
                                   return std::string(
                                       model::FORCE_SYMMETRY_WORDS[static_cast<std::size_t>(card.symmetricXz)]);
                               });
                       });
        registerColumn(catalogue, type, "symmetricXy",
                       [](const auto& model)
                       {
                           return exportCardValues(
                               model->template table<AeroDownwashTable>(), [](const model::AeroDownwashCard& card)
                               {
                                   return std::string(
                                       model::FORCE_SYMMETRY_WORDS[static_cast<std::size_t>(card.symmetricXy)]);
                               });
                       });
        registerColumn(catalogue, type, "matrixName",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroDownwashTable>(),
                                                   [](const model::AeroDownwashCard& card) { return card.matrixName; });
                       });
    }
    {
        using model::AeroFactorListTable;
        const std::uint16_t type = model::typeIndexOf<AeroFactorListTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroFactorListTable>().idColumn()); });
        registerColumn(catalogue, type, "numbers", [](const auto& model)
                       { return exportVariableColumn(model->template table<AeroFactorListTable>().valuesColumn()); });
    }
    {
        using model::AeroForceVectorTable;
        const std::uint16_t type = model::typeIndexOf<AeroForceVectorTable>();
        registerColumn(catalogue, type, "controlVectorId", [](const auto& model)
                       { return exportColumn(model->template table<AeroForceVectorTable>().controlVectorIdColumn()); });
        // The fields of the card: the Mach number and the symmetries the vector is given for, and where it is.
        registerColumn(catalogue, type, "machNumber",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroForceVectorTable>(),
                                                   [](const model::AeroForceVectorCard& card) { return card.machNumber; });
                       });
        registerColumn(catalogue, type, "symmetricXz",
                       [](const auto& model)
                       {
                           return exportCardValues(
                               model->template table<AeroForceVectorTable>(), [](const model::AeroForceVectorCard& card)
                               {
                                   return std::string(
                                       model::FORCE_SYMMETRY_WORDS[static_cast<std::size_t>(card.symmetricXz)]);
                               });
                       });
        registerColumn(catalogue, type, "symmetricXy",
                       [](const auto& model)
                       {
                           return exportCardValues(
                               model->template table<AeroForceVectorTable>(), [](const model::AeroForceVectorCard& card)
                               {
                                   return std::string(
                                       model::FORCE_SYMMETRY_WORDS[static_cast<std::size_t>(card.symmetricXy)]);
                               });
                       });
        registerColumn(catalogue, type, "mesh",
                       [](const auto& model)
                       {
                           return exportCardValues(
                               model->template table<AeroForceVectorTable>(), [](const model::AeroForceVectorCard& card)
                               {
                                   return std::string(
                                       model::AERO_FORCE_VECTOR_MESH_WORDS[static_cast<std::size_t>(card.mesh)]);
                               });
                       });
        registerColumn(catalogue, type, "loadSetId",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroForceVectorTable>(),
                                                   [](const model::AeroForceVectorCard& card)
                                                   { return card.loadSetId; });
                       });
        // The name of the matrix of forces of the aerodynamic mesh; empty for a load set of the structure.
        registerColumn(catalogue, type, "matrixName",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroForceVectorTable>(),
                                                   [](const model::AeroForceVectorCard& card)
                                                   { return card.matrixName.value_or(std::string()); });
                       });
        registerColumn(catalogue, type, "perUnitPressure",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroForceVectorTable>(),
                                                   [](const model::AeroForceVectorCard& card)
                                                   { return static_cast<std::uint8_t>(card.perUnitPressure ? 1 : 0); });
                       });
    }
    {
        using model::AeroNodeTable;
        const std::uint16_t type = model::typeIndexOf<AeroNodeTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroNodeTable>().idColumn()); });
    }
    {
        using model::AeroTrimLinkCard;
        using model::AeroTrimLinkTable;
        const std::uint16_t type = model::typeIndexOf<AeroTrimLinkTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroTrimLinkTable>().idColumn()); });
        registerColumn(catalogue, type, "always",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroTrimLinkTable>(),
                                                   [](const AeroTrimLinkCard& card)
                                                   { return static_cast<std::uint8_t>(card.always ? 1 : 0); });
                       });
        registerColumn(catalogue, type, "dependentLabel",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroTrimLinkTable>(),
                                                   [](const AeroTrimLinkCard& card) { return card.dependentLabel; });
                       });
        registerColumn(catalogue, type, "termLabels",
                       [](const auto& model)
                       {
                           auto& table = model->template table<AeroTrimLinkTable>();
                           std::vector<std::vector<std::string>> labels;
                           for (std::uint32_t row = 0; row < table.rows().rowCount(); ++row)
                           {
                               std::vector<std::string>& own = labels.emplace_back();
                               for (const model::LabeledValue& term : table.card(row).terms)
                                   own.push_back(term.label);
                           }
                           return exportTextListColumn(labels);
                       });
        registerColumn(catalogue, type, "termCoefficients",
                       [](const auto& model)
                       {
                           return exportCardLists(model->template table<AeroTrimLinkTable>(),
                                                  [](const AeroTrimLinkCard& card)
                                                  {
                                                      std::vector<double> values;
                                                      for (const model::LabeledValue& term : card.terms)
                                                          values.push_back(term.value);
                                                      return values;
                                                  });
                       });
    }
    {
        using model::AeroBoxListTable;
        const std::uint16_t type = model::typeIndexOf<AeroBoxListTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroBoxListTable>().idColumn()); });
        registerColumn(catalogue, type, "runs", [](const auto& model)
                       { return exportVariableColumn(model->template table<AeroBoxListTable>().runsColumn()); });
    }
    {
        using model::AeroLabelListTable;
        const std::uint16_t type = model::typeIndexOf<AeroLabelListTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroLabelListTable>().idColumn()); });
    }
    {
        using model::AeroControllerTable;
        const std::uint16_t type = model::typeIndexOf<AeroControllerTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroControllerTable>().idColumn()); });
        registerColumn(catalogue, type, "label", [](const auto& model)
                       { return exportTextColumn(model->template table<AeroControllerTable>().labelColumn()); });
        registerColumn(catalogue, type, "units", [](const auto& model)
                       { return exportTextColumn(model->template table<AeroControllerTable>().unitsColumn()); });
    }
    {
        using model::AeroPressureVectorTable;
        const std::uint16_t type = model::typeIndexOf<AeroPressureVectorTable>();
        registerColumn(
            catalogue, type, "controlVectorId", [](const auto& model)
            { return exportColumn(model->template table<AeroPressureVectorTable>().controlVectorIdColumn()); });
        // The fields of the card: the Mach number and the symmetries the vector is given for, and where it is.
        registerColumn(catalogue, type, "machNumber",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroPressureVectorTable>(),
                                                   [](const model::AeroPressureVectorCard& card) { return card.machNumber; });
                       });
        registerColumn(catalogue, type, "symmetricXz",
                       [](const auto& model)
                       {
                           return exportCardValues(
                               model->template table<AeroPressureVectorTable>(), [](const model::AeroPressureVectorCard& card)
                               {
                                   return std::string(
                                       model::FORCE_SYMMETRY_WORDS[static_cast<std::size_t>(card.symmetricXz)]);
                               });
                       });
        registerColumn(catalogue, type, "symmetricXy",
                       [](const auto& model)
                       {
                           return exportCardValues(
                               model->template table<AeroPressureVectorTable>(), [](const model::AeroPressureVectorCard& card)
                               {
                                   return std::string(
                                       model::FORCE_SYMMETRY_WORDS[static_cast<std::size_t>(card.symmetricXy)]);
                               });
                       });
        registerColumn(catalogue, type, "matrixName",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroPressureVectorTable>(),
                                                   [](const model::AeroPressureVectorCard& card) { return card.matrixName; });
                       });
    }
    {
        using model::AeroQuad4Table;
        const std::uint16_t type = model::typeIndexOf<AeroQuad4Table>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroQuad4Table>().idColumn()); });
    }
    {
        using model::AeroUnsteadyParamsTable;
        const std::uint16_t type = model::typeIndexOf<AeroUnsteadyParamsTable>();
        registerColumn(catalogue, type, "aeroFrameId", [](const auto& model)
                       { return exportColumn(model->template table<AeroUnsteadyParamsTable>().aeroFrameIdColumn()); });
        registerColumn(catalogue, type, "velocity", [](const auto& model)
                       { return exportColumn(model->template table<AeroUnsteadyParamsTable>().velocityColumn()); });
        registerColumn(
            catalogue, type, "referenceChord", [](const auto& model)
            { return exportColumn(model->template table<AeroUnsteadyParamsTable>().referenceChordColumn()); });
        registerColumn(
            catalogue, type, "referenceDensity", [](const auto& model)
            { return exportColumn(model->template table<AeroUnsteadyParamsTable>().referenceDensityColumn()); });
        registerColumn(catalogue, type, "symmetricXz", [](const auto& model)
                       { return exportColumn(model->template table<AeroUnsteadyParamsTable>().symmetricXzColumn()); });
        registerColumn(catalogue, type, "symmetricXy", [](const auto& model)
                       { return exportColumn(model->template table<AeroUnsteadyParamsTable>().symmetricXyColumn()); });
    }
    {
        using model::AeroStaticParamsTable;
        const std::uint16_t type = model::typeIndexOf<AeroStaticParamsTable>();
        registerColumn(catalogue, type, "aeroFrameId", [](const auto& model)
                       { return exportColumn(model->template table<AeroStaticParamsTable>().aeroFrameIdColumn()); });
        registerColumn(
            catalogue, type, "referenceFrameId", [](const auto& model)
            { return exportColumn(model->template table<AeroStaticParamsTable>().referenceFrameIdColumn()); });
        registerColumn(catalogue, type, "referenceChord", [](const auto& model)
                       { return exportColumn(model->template table<AeroStaticParamsTable>().referenceChordColumn()); });
        registerColumn(catalogue, type, "referenceSpan", [](const auto& model)
                       { return exportColumn(model->template table<AeroStaticParamsTable>().referenceSpanColumn()); });
        registerColumn(catalogue, type, "referenceArea", [](const auto& model)
                       { return exportColumn(model->template table<AeroStaticParamsTable>().referenceAreaColumn()); });
        registerColumn(catalogue, type, "symmetricXz", [](const auto& model)
                       { return exportColumn(model->template table<AeroStaticParamsTable>().symmetricXzColumn()); });
        registerColumn(catalogue, type, "symmetricXy", [](const auto& model)
                       { return exportColumn(model->template table<AeroStaticParamsTable>().symmetricXyColumn()); });
    }
    {
        using model::AeroNodeScaleTable;
        const std::uint16_t type = model::typeIndexOf<AeroNodeScaleTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroNodeScaleTable>().idColumn()); });
    }
    {
        using model::AeroRigidTrimVariableTable;
        const std::uint16_t type = model::typeIndexOf<AeroRigidTrimVariableTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroRigidTrimVariableTable>().idColumn()); });
        registerColumn(catalogue, type, "label", [](const auto& model)
                       { return exportTextColumn(model->template table<AeroRigidTrimVariableTable>().labelColumn()); });
    }
    {
        using model::AeroControlSurfaceTable;
        const std::uint16_t type = model::typeIndexOf<AeroControlSurfaceTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroControlSurfaceTable>().idColumn()); });
        registerColumn(catalogue, type, "label", [](const auto& model)
                       { return exportTextColumn(model->template table<AeroControlSurfaceTable>().labelColumn()); });
        registerColumn(catalogue, type, "frameId1", [](const auto& model)
                       { return exportColumn(model->template table<AeroControlSurfaceTable>().frameId1Column()); });
        registerColumn(catalogue, type, "boxListId1", [](const auto& model)
                       { return exportColumn(model->template table<AeroControlSurfaceTable>().boxListId1Column()); });
        registerColumn(catalogue, type, "frameId2", [](const auto& model)
                       { return exportColumn(model->template table<AeroControlSurfaceTable>().frameId2Column()); });
        registerColumn(catalogue, type, "boxListId2", [](const auto& model)
                       { return exportColumn(model->template table<AeroControlSurfaceTable>().boxListId2Column()); });
        registerColumn(
            catalogue, type, "effectiveness", [](const auto& model)
            { return exportColumn(model->template table<AeroControlSurfaceTable>().effectivenessColumn()); });
        registerColumn(
            catalogue, type, "linearDownwash", [](const auto& model)
            { return exportColumn(model->template table<AeroControlSurfaceTable>().linearDownwashColumn()); });
        registerColumn(
            catalogue, type, "referenceChord", [](const auto& model)
            { return exportColumn(model->template table<AeroControlSurfaceTable>().referenceChordColumn()); });
        registerColumn(
            catalogue, type, "referenceArea", [](const auto& model)
            { return exportColumn(model->template table<AeroControlSurfaceTable>().referenceAreaColumn()); });
        registerColumn(
            catalogue, type, "deflectionLowerLimit", [](const auto& model)
            { return exportColumn(model->template table<AeroControlSurfaceTable>().deflectionLowerLimitColumn()); });
        registerColumn(
            catalogue, type, "deflectionUpperLimit", [](const auto& model)
            { return exportColumn(model->template table<AeroControlSurfaceTable>().deflectionUpperLimitColumn()); });
        registerColumn(
            catalogue, type, "hingeMomentLowerLimit", [](const auto& model)
            { return exportColumn(model->template table<AeroControlSurfaceTable>().hingeMomentLowerLimitColumn()); });
        registerColumn(
            catalogue, type, "hingeMomentUpperLimit", [](const auto& model)
            { return exportColumn(model->template table<AeroControlSurfaceTable>().hingeMomentUpperLimitColumn()); });
        registerColumn(
            catalogue, type, "lowerLimitTableId", [](const auto& model)
            { return exportColumn(model->template table<AeroControlSurfaceTable>().lowerLimitTableIdColumn()); });
        registerColumn(
            catalogue, type, "upperLimitTableId", [](const auto& model)
            { return exportColumn(model->template table<AeroControlSurfaceTable>().upperLimitTableIdColumn()); });
    }
    {
        using model::AeroControlSurfaceNodesTable;
        const std::uint16_t type = model::typeIndexOf<AeroControlSurfaceNodesTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroControlSurfaceNodesTable>().idColumn()); });
    }
    {
        using model::AeroTria3Table;
        const std::uint16_t type = model::typeIndexOf<AeroTria3Table>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroTria3Table>().idColumn()); });
    }
    {
        using model::AeroLiftingPanelTable;
        const std::uint16_t type = model::typeIndexOf<AeroLiftingPanelTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroLiftingPanelTable>().idColumn()); });
        registerColumn(catalogue, type, "propId", [](const auto& model)
                       { return exportColumn(model->template table<AeroLiftingPanelTable>().propIdColumn()); });
        registerColumn(
            catalogue, type, "positionFrameId", [](const auto& model)
            { return exportColumn(model->template table<AeroLiftingPanelTable>().positionFrameIdColumn()); });
        registerColumn(catalogue, type, "spanBoxCount", [](const auto& model)
                       { return exportColumn(model->template table<AeroLiftingPanelTable>().spanBoxCountColumn()); });
        registerColumn(catalogue, type, "chordBoxCount", [](const auto& model)
                       { return exportColumn(model->template table<AeroLiftingPanelTable>().chordBoxCountColumn()); });
        registerColumn(
            catalogue, type, "spanDivisionListId", [](const auto& model)
            { return exportColumn(model->template table<AeroLiftingPanelTable>().spanDivisionListIdColumn()); });
        registerColumn(
            catalogue, type, "chordDivisionListId", [](const auto& model)
            { return exportColumn(model->template table<AeroLiftingPanelTable>().chordDivisionListIdColumn()); });
        registerColumn(
            catalogue, type, "interferenceGroupId", [](const auto& model)
            { return exportColumn(model->template table<AeroLiftingPanelTable>().interferenceGroupIdColumn()); });
        registerColumn(catalogue, type, "point1", [](const auto& model)
                       { return exportColumn(model->template table<AeroLiftingPanelTable>().point1Column()); });
        registerColumn(catalogue, type, "rootChord", [](const auto& model)
                       { return exportColumn(model->template table<AeroLiftingPanelTable>().rootChordColumn()); });
        registerColumn(catalogue, type, "point4", [](const auto& model)
                       { return exportColumn(model->template table<AeroLiftingPanelTable>().point4Column()); });
        registerColumn(catalogue, type, "tipChord", [](const auto& model)
                       { return exportColumn(model->template table<AeroLiftingPanelTable>().tipChordColumn()); });
    }
    {
        using model::AeroBodyTable;
        const std::uint16_t type = model::typeIndexOf<AeroBodyTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyTable>().idColumn()); });
        registerColumn(catalogue, type, "propId", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyTable>().propIdColumn()); });
        registerColumn(catalogue, type, "positionFrameId", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyTable>().positionFrameIdColumn()); });
        registerColumn(catalogue, type, "slenderElemCount", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyTable>().slenderElemCountColumn()); });
        registerColumn(catalogue, type, "interferenceElemCount", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyTable>().interferenceElemCountColumn()); });
        registerColumn(catalogue, type, "slenderListId", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyTable>().slenderListIdColumn()); });
        registerColumn(catalogue, type, "interferenceListId", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyTable>().interferenceListIdColumn()); });
        registerColumn(catalogue, type, "interferenceGroupId", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyTable>().interferenceGroupIdColumn()); });
        registerColumn(catalogue, type, "point1", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyTable>().point1Column()); });
        registerColumn(catalogue, type, "length", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyTable>().lengthColumn()); });
    }
    {
        using model::AeroMachBoxPanelTable;
        const std::uint16_t type = model::typeIndexOf<AeroMachBoxPanelTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroMachBoxPanelTable>().idColumn()); });
    }
    {
        using model::AeroStripPanelTable;
        const std::uint16_t type = model::typeIndexOf<AeroStripPanelTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroStripPanelTable>().idColumn()); });
    }
    {
        using model::AeroPistonPanelTable;
        const std::uint16_t type = model::typeIndexOf<AeroPistonPanelTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroPistonPanelTable>().idColumn()); });
    }
    {
        using model::AeroControlScheduleTable;
        const std::uint16_t type = model::typeIndexOf<AeroControlScheduleTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroControlScheduleTable>().idColumn()); });
        // The fields of the card: the AeroControlSurface it schedules and its three AeroFactorList (0: blank).
        const auto registerField = [&](const char* name, base::EntityId model::AeroControlScheduleCard::* field)
        {
            registerColumn(catalogue, type, name,
                           [field](const auto& model)
                           {
                               return exportCardValues(model->template table<AeroControlScheduleTable>(),
                                                       [field](const model::AeroControlScheduleCard& card)
                                                       { return card.*field; });
                           });
        };
        registerField("controlSurfaceId", &model::AeroControlScheduleCard::controlSurfaceId);
        registerField("angleOfAttackListId", &model::AeroControlScheduleCard::angleOfAttackListId);
        registerField("machListId", &model::AeroControlScheduleCard::machListId);
        registerField("scheduleListId", &model::AeroControlScheduleCard::scheduleListId);
    }
    {
        using model::AeroDivergenceTable;
        const std::uint16_t type = model::typeIndexOf<AeroDivergenceTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroDivergenceTable>().idColumn()); });
        registerColumn(catalogue, type, "rootCount",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroDivergenceTable>(),
                                                   [](const model::AeroDivergenceCard& card)
                                                   { return card.rootCount; });
                       });
        registerColumn(catalogue, type, "machNumbers",
                       [](const auto& model)
                       {
                           return exportCardLists(model->template table<AeroDivergenceTable>(),
                                                  [](const model::AeroDivergenceCard& card) { return card.machs; });
                       });
    }
    {
        using model::AeroFlutterFactorsTable;
        const std::uint16_t type = model::typeIndexOf<AeroFlutterFactorsTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterFactorsTable>().idColumn()); });
        registerColumn(
            catalogue, type, "factors", [](const auto& model)
            { return exportVariableColumn(model->template table<AeroFlutterFactorsTable>().factorsColumn()); });
        registerColumn(catalogue, type, "isRange", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterFactorsTable>().isRangeColumn()); });
        registerColumn(catalogue, type, "factor1", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterFactorsTable>().factor1Column()); });
        registerColumn(catalogue, type, "factorLast", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterFactorsTable>().factorLastColumn()); });
        registerColumn(catalogue, type, "factorCount", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterFactorsTable>().factorCountColumn()); });
        registerColumn(catalogue, type, "factorMid", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterFactorsTable>().factorMidColumn()); });
    }
    {
        using model::AeroFlutterTable;
        const std::uint16_t type = model::typeIndexOf<AeroFlutterTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterTable>().idColumn()); });
        registerColumn(catalogue, type, "method", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterTable>().methodColumn()); });
        registerColumn(catalogue, type, "densityFactorsId", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterTable>().densityFactorsIdColumn()); });
        registerColumn(catalogue, type, "machFactorsId", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterTable>().machFactorsIdColumn()); });
        registerColumn(
            catalogue, type, "reducedFreqFactorsId", [](const auto& model)
            { return exportColumn(model->template table<AeroFlutterTable>().reducedFreqFactorsIdColumn()); });
        registerColumn(catalogue, type, "interpolationMethod", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterTable>().interpolationMethodColumn()); });
        registerColumn(catalogue, type, "eigenvalueCount", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterTable>().eigenvalueCountColumn()); });
        registerColumn(catalogue, type, "maxFrequency", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterTable>().maxFrequencyColumn()); });
        registerColumn(catalogue, type, "epsilon", [](const auto& model)
                       { return exportColumn(model->template table<AeroFlutterTable>().epsilonColumn()); });
    }
    {
        using model::AeroGustTable;
        const std::uint16_t type = model::typeIndexOf<AeroGustTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroGustTable>().idColumn()); });
        registerColumn(catalogue, type, "dynamicLoadId", [](const auto& model)
                       { return exportColumn(model->template table<AeroGustTable>().dynamicLoadIdColumn()); });
        registerColumn(catalogue, type, "gustScale", [](const auto& model)
                       { return exportColumn(model->template table<AeroGustTable>().gustScaleColumn()); });
        registerColumn(catalogue, type, "gustOriginX", [](const auto& model)
                       { return exportColumn(model->template table<AeroGustTable>().gustOriginXColumn()); });
        registerColumn(catalogue, type, "velocity", [](const auto& model)
                       { return exportColumn(model->template table<AeroGustTable>().velocityColumn()); });
    }
    {
        using model::AeroMachFreqTableTable;
        const std::uint16_t type = model::typeIndexOf<AeroMachFreqTableTable>();
        registerColumn(catalogue, type, "machs", [](const auto& model)
                       { return exportVariableColumn(model->template table<AeroMachFreqTableTable>().machsColumn()); });
        registerColumn(
            catalogue, type, "frequencies", [](const auto& model)
            { return exportVariableColumn(model->template table<AeroMachFreqTableTable>().frequenciesColumn()); });
    }
    {
        using model::AeroMachFreqPairsTable;
        const std::uint16_t type = model::typeIndexOf<AeroMachFreqPairsTable>();
        registerColumn(catalogue, type, "pairs", [](const auto& model)
                       { return exportVariableColumn(model->template table<AeroMachFreqPairsTable>().pairsColumn()); });
    }
    {
        using model::AeroLiftingPanelPropTable;
        const std::uint16_t type = model::typeIndexOf<AeroLiftingPanelPropTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroLiftingPanelPropTable>().idColumn()); });
        registerColumn(catalogue, type, "bodies", [](const auto& model)
                       { return exportColumn(model->template table<AeroLiftingPanelPropTable>().bodiesColumn()); });
    }
    {
        using model::AeroBodyPropTable;
        const std::uint16_t type = model::typeIndexOf<AeroBodyPropTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyPropTable>().idColumn()); });
        registerColumn(catalogue, type, "orientation", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyPropTable>().orientationColumn()); });
        registerColumn(catalogue, type, "width", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyPropTable>().widthColumn()); });
        registerColumn(catalogue, type, "aspectRatio", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyPropTable>().aspectRatioColumn()); });
        registerColumn(
            catalogue, type, "slenderHalfWidthListId", [](const auto& model)
            { return exportColumn(model->template table<AeroBodyPropTable>().slenderHalfWidthListIdColumn()); });
        registerColumn(
            catalogue, type, "interferenceHalfWidthListId", [](const auto& model)
            { return exportColumn(model->template table<AeroBodyPropTable>().interferenceHalfWidthListIdColumn()); });
        registerColumn(catalogue, type, "angleListId1", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyPropTable>().angleListId1Column()); });
        registerColumn(catalogue, type, "angleListId2", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyPropTable>().angleListId2Column()); });
        registerColumn(
            catalogue, type, "angleList1FirstElem", [](const auto& model)
            { return exportColumn(model->template table<AeroBodyPropTable>().angleList1FirstElemColumn()); });
        registerColumn(catalogue, type, "angleList1LastElem", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyPropTable>().angleList1LastElemColumn()); });
        registerColumn(
            catalogue, type, "angleList2FirstElem", [](const auto& model)
            { return exportColumn(model->template table<AeroBodyPropTable>().angleList2FirstElemColumn()); });
        registerColumn(catalogue, type, "angleList2LastElem", [](const auto& model)
                       { return exportColumn(model->template table<AeroBodyPropTable>().angleList2LastElemColumn()); });
    }
    {
        using model::AeroMachBoxPropTable;
        const std::uint16_t type = model::typeIndexOf<AeroMachBoxPropTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroMachBoxPropTable>().idColumn()); });
    }
    {
        using model::AeroStripPropTable;
        const std::uint16_t type = model::typeIndexOf<AeroStripPropTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroStripPropTable>().idColumn()); });
    }
    {
        using model::AeroPistonPropTable;
        const std::uint16_t type = model::typeIndexOf<AeroPistonPropTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroPistonPropTable>().idColumn()); });
    }
    {
        using model::AeroSplineStripBlendTable;
        const std::uint16_t type = model::typeIndexOf<AeroSplineStripBlendTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroSplineStripBlendTable>().idColumn()); });
    }
    {
        using model::AeroSplineCurveBlendTable;
        const std::uint16_t type = model::typeIndexOf<AeroSplineCurveBlendTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroSplineCurveBlendTable>().idColumn()); });
    }
    {
        using model::AeroSurfaceSplineTable;
        const std::uint16_t type = model::typeIndexOf<AeroSurfaceSplineTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineTable>().idColumn()); });
        registerColumn(catalogue, type, "aeroPanelId", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineTable>().aeroPanelIdColumn()); });
        registerColumn(catalogue, type, "firstBox", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineTable>().firstBoxColumn()); });
        registerColumn(catalogue, type, "lastBox", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineTable>().lastBoxColumn()); });
        registerColumn(catalogue, type, "nodeSetId", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineTable>().nodeSetIdColumn()); });
        registerColumn(
            catalogue, type, "linearFlexibility", [](const auto& model)
            { return exportColumn(model->template table<AeroSurfaceSplineTable>().linearFlexibilityColumn()); });
        registerColumn(catalogue, type, "method", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineTable>().methodColumn()); });
        registerColumn(catalogue, type, "usage", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineTable>().usageColumn()); });
        registerColumn(catalogue, type, "elemCountX", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineTable>().elemCountXColumn()); });
        registerColumn(catalogue, type, "elemCountY", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineTable>().elemCountYColumn()); });
    }
    {
        using model::AeroBeamSplineTable;
        const std::uint16_t type = model::typeIndexOf<AeroBeamSplineTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineTable>().idColumn()); });
        registerColumn(catalogue, type, "aeroPanelId", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineTable>().aeroPanelIdColumn()); });
        registerColumn(catalogue, type, "firstBox", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineTable>().firstBoxColumn()); });
        registerColumn(catalogue, type, "lastBox", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineTable>().lastBoxColumn()); });
        registerColumn(catalogue, type, "nodeSetId", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineTable>().nodeSetIdColumn()); });
        registerColumn(
            catalogue, type, "linearFlexibility", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineTable>().linearFlexibilityColumn()); });
        registerColumn(
            catalogue, type, "bendingTorsionRatio", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineTable>().bendingTorsionRatioColumn()); });
        registerColumn(catalogue, type, "frameId", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineTable>().frameIdColumn()); });
        registerColumn(
            catalogue, type, "rotationFlexibilityX", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineTable>().rotationFlexibilityXColumn()); });
        registerColumn(
            catalogue, type, "rotationFlexibilityY", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineTable>().rotationFlexibilityYColumn()); });
        registerColumn(catalogue, type, "usage", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineTable>().usageColumn()); });
    }
    {
        using model::AeroSplineEquationTable;
        const std::uint16_t type = model::typeIndexOf<AeroSplineEquationTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroSplineEquationTable>().idColumn()); });
        // The component of the box the equation gives, and its terms: the grid point, its component and the
        // coefficient of each.
        registerColumn(catalogue, type, "component",
                       [](const auto& model)
                       {
                           return exportCardValues(model->template table<AeroSplineEquationTable>(),
                                                   [](const model::AeroSplineEquationCard& card)
                                                   { return card.component; });
                       });
        registerColumn(catalogue, type, "nodes",
                       [](const auto& model)
                       {
                           return exportCardLists(model->template table<AeroSplineEquationTable>(),
                                                  [](const model::AeroSplineEquationCard& card)
                                                  {
                                                      std::vector<base::EntityId> nodes;
                                                      for (const auto& point : card.points)
                                                          nodes.push_back(point.node);
                                                      return nodes;
                                                  });
                       });
        registerColumn(catalogue, type, "components",
                       [](const auto& model)
                       {
                           return exportCardLists(model->template table<AeroSplineEquationTable>(),
                                                  [](const model::AeroSplineEquationCard& card)
                                                  {
                                                      std::vector<std::int32_t> components;
                                                      for (const auto& point : card.points)
                                                          components.push_back(point.component);
                                                      return components;
                                                  });
                       });
        registerColumn(catalogue, type, "coefficients",
                       [](const auto& model)
                       {
                           return exportCardLists(model->template table<AeroSplineEquationTable>(),
                                                  [](const model::AeroSplineEquationCard& card)
                                                  {
                                                      std::vector<double> coefficients;
                                                      for (const auto& point : card.points)
                                                          coefficients.push_back(point.coefficient);
                                                      return coefficients;
                                                  });
                       });
    }
    {
        using model::AeroSurfaceSplineBoxListTable;
        const std::uint16_t type = model::typeIndexOf<AeroSurfaceSplineBoxListTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineBoxListTable>().idColumn()); });
        registerColumn(
            catalogue, type, "aeroPanelId", [](const auto& model)
            { return exportColumn(model->template table<AeroSurfaceSplineBoxListTable>().aeroPanelIdColumn()); });
        registerColumn(
            catalogue, type, "aeroBoxListId", [](const auto& model)
            { return exportColumn(model->template table<AeroSurfaceSplineBoxListTable>().aeroBoxListIdColumn()); });
        registerColumn(
            catalogue, type, "nodeSetId", [](const auto& model)
            { return exportColumn(model->template table<AeroSurfaceSplineBoxListTable>().nodeSetIdColumn()); });
        registerColumn(
            catalogue, type, "linearFlexibility", [](const auto& model)
            { return exportColumn(model->template table<AeroSurfaceSplineBoxListTable>().linearFlexibilityColumn()); });
        registerColumn(catalogue, type, "method", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineBoxListTable>().methodColumn()); });
        registerColumn(catalogue, type, "usage", [](const auto& model)
                       { return exportColumn(model->template table<AeroSurfaceSplineBoxListTable>().usageColumn()); });
        registerColumn(
            catalogue, type, "elemCountX", [](const auto& model)
            { return exportColumn(model->template table<AeroSurfaceSplineBoxListTable>().elemCountXColumn()); });
        registerColumn(
            catalogue, type, "elemCountY", [](const auto& model)
            { return exportColumn(model->template table<AeroSurfaceSplineBoxListTable>().elemCountYColumn()); });
        registerColumn(
            catalogue, type, "functionKind", [](const auto& model)
            { return exportColumn(model->template table<AeroSurfaceSplineBoxListTable>().functionKindColumn()); });
        registerColumn(
            catalogue, type, "coreRadius", [](const auto& model)
            { return exportColumn(model->template table<AeroSurfaceSplineBoxListTable>().coreRadiusColumn()); });
    }
    {
        using model::AeroBeamSplineBoxListTable;
        const std::uint16_t type = model::typeIndexOf<AeroBeamSplineBoxListTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().idColumn()); });
        registerColumn(
            catalogue, type, "aeroPanelId", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().aeroPanelIdColumn()); });
        registerColumn(
            catalogue, type, "aeroBoxListId", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().aeroBoxListIdColumn()); });
        registerColumn(catalogue, type, "nodeSetId", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().nodeSetIdColumn()); });
        registerColumn(
            catalogue, type, "linearFlexibility", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().linearFlexibilityColumn()); });
        registerColumn(
            catalogue, type, "bendingTorsionRatio", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().bendingTorsionRatioColumn()); });
        registerColumn(catalogue, type, "frameId", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().frameIdColumn()); });
        registerColumn(
            catalogue, type, "rotationFlexibilityX", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().rotationFlexibilityXColumn()); });
        registerColumn(
            catalogue, type, "rotationFlexibilityY", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().rotationFlexibilityYColumn()); });
        registerColumn(catalogue, type, "usage", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().usageColumn()); });
        registerColumn(catalogue, type, "method", [](const auto& model)
                       { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().methodColumn()); });
        registerColumn(
            catalogue, type, "functionKind", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().functionKindColumn()); });
        registerColumn(
            catalogue, type, "coreRadius", [](const auto& model)
            { return exportColumn(model->template table<AeroBeamSplineBoxListTable>().coreRadiusColumn()); });
    }
    {
        using model::AeroFiniteSurfaceSplineTable;
        const std::uint16_t type = model::typeIndexOf<AeroFiniteSurfaceSplineTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroFiniteSurfaceSplineTable>().idColumn()); });
    }
    {
        using model::AeroFiniteBeamSplineTable;
        const std::uint16_t type = model::typeIndexOf<AeroFiniteBeamSplineTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroFiniteBeamSplineTable>().idColumn()); });
    }
    {
        using model::AeroUserSplineTable;
        const std::uint16_t type = model::typeIndexOf<AeroUserSplineTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroUserSplineTable>().idColumn()); });
    }
    {
        using model::AeroRigidSplineTable;
        const std::uint16_t type = model::typeIndexOf<AeroRigidSplineTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroRigidSplineTable>().idColumn()); });
        // The degrees of freedom that hold the rigid body: the grid point and the components of each pair.
        registerColumn(catalogue, type, "nodes",
                       [](const auto& model)
                       {
                           return exportCardLists(model->template table<AeroRigidSplineTable>(),
                                                  [](const model::AeroRigidSplineCard& card)
                                                  {
                                                      std::vector<base::EntityId> nodes;
                                                      for (const model::DofPair& dof : card.dofs)
                                                          nodes.push_back(dof.node);
                                                      return nodes;
                                                  });
                       });
        registerColumn(catalogue, type, "components",
                       [](const auto& model)
                       {
                           return exportCardLists(model->template table<AeroRigidSplineTable>(),
                                                  [](const model::AeroRigidSplineCard& card)
                                                  {
                                                      std::vector<std::int32_t> components;
                                                      for (const model::DofPair& dof : card.dofs)
                                                          components.push_back(dof.components);
                                                      return components;
                                                  });
                       });
    }
    {
        using model::AeroSplineRelaxationTable;
        const std::uint16_t type = model::typeIndexOf<AeroSplineRelaxationTable>();
        registerColumn(catalogue, type, "splineId1", [](const auto& model)
                       { return exportColumn(model->template table<AeroSplineRelaxationTable>().splineId1Column()); });
    }
    {
        using model::AeroTrimTable;
        const std::uint16_t type = model::typeIndexOf<AeroTrimTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroTrimTable>().idColumn()); });
    }
    {
        using model::AeroTrim2Table;
        const std::uint16_t type = model::typeIndexOf<AeroTrim2Table>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroTrim2Table>().idColumn()); });
    }
    {
        using model::AeroControlVectorTable;
        const std::uint16_t type = model::typeIndexOf<AeroControlVectorTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroControlVectorTable>().idColumn()); });
        // The pairs of the card: the label of each variable and its magnitude.
        registerColumn(catalogue, type, "labels",
                       [](const auto& model)
                       {
                           auto& table = model->template table<AeroControlVectorTable>();
                           std::vector<std::vector<std::string>> labels;
                           for (std::uint32_t row = 0; row < table.rows().rowCount(); ++row)
                           {
                               std::vector<std::string>& own = labels.emplace_back();
                               for (const model::LabeledValue& variable : table.card(row).variables)
                                   own.push_back(variable.label);
                           }
                           return exportTextListColumn(labels);
                       });
        registerColumn(catalogue, type, "values",
                       [](const auto& model)
                       {
                           return exportCardLists(model->template table<AeroControlVectorTable>(),
                                                  [](const model::AeroControlVectorCard& card)
                                                  {
                                                      std::vector<double> values;
                                                      for (const model::LabeledValue& variable : card.variables)
                                                          values.push_back(variable.value);
                                                      return values;
                                                  });
                       });
    }
}

} // namespace oor::query::column_export
