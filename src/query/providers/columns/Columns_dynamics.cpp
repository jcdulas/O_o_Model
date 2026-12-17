// The stored columns of the cards of the family "dynamics", for the query engine (ColumnExport.hpp).
// One block a card type: its type index, then a getter a column.

#include "oor/base/text/DigitSets.hpp"
#include "oor/base/text/TextUtilities.hpp"
#include "oor/model/cards/dynamics/acousticSourceLoad/AcousticSourceLoadTable.hpp"
#include "oor/model/cards/dynamics/bucklingEigenMethod/BucklingEigenMethodTable.hpp"
#include "oor/model/cards/dynamics/complexEigenMethod/ComplexEigenMethodTable.hpp"
#include "oor/model/cards/dynamics/complexEigenPoles/ComplexEigenPolesTable.hpp"
#include "oor/model/cards/dynamics/dynamicLoadCombination/DynamicLoadCombinationTable.hpp"
#include "oor/model/cards/dynamics/dynamicLoadDelay/DynamicLoadDelayTable.hpp"
#include "oor/model/cards/dynamics/dynamicLoadPhase/DynamicLoadPhaseTable.hpp"
#include "oor/model/cards/dynamics/dynamicLoadScale/DynamicLoadScaleTable.hpp"
#include "oor/model/cards/dynamics/freqBetweenModes/FreqBetweenModesTable.hpp"
#include "oor/model/cards/dynamics/freqLinearSteps/FreqLinearStepsTable.hpp"
#include "oor/model/cards/dynamics/freqList/FreqListTable.hpp"
#include "oor/model/cards/dynamics/freqLogSteps/FreqLogStepsTable.hpp"
#include "oor/model/cards/dynamics/freqModeFractions/FreqModeFractionsTable.hpp"
#include "oor/model/cards/dynamics/freqResponseLoadAmplitudePhase/FreqResponseLoadAmplitudePhaseTable.hpp"
#include "oor/model/cards/dynamics/freqResponseLoadRealImag/FreqResponseLoadRealImagTable.hpp"
#include "oor/model/cards/dynamics/freqSpreadAroundModes/FreqSpreadAroundModesTable.hpp"
#include "oor/model/cards/dynamics/frfAssemblyLoadDelay/FrfAssemblyLoadDelayTable.hpp"
#include "oor/model/cards/dynamics/frfAssemblyLoadPhase/FrfAssemblyLoadPhaseTable.hpp"
#include "oor/model/cards/dynamics/frfAssemblyLoadScale/FrfAssemblyLoadScaleTable.hpp"
#include "oor/model/cards/dynamics/frfComponent/FrfComponentTable.hpp"
#include "oor/model/cards/dynamics/frfConnection/FrfConnectionTable.hpp"
#include "oor/model/cards/dynamics/frfExcitationDof/FrfExcitationDofTable.hpp"
#include "oor/model/cards/dynamics/frfExcitationDofList/FrfExcitationDofListTable.hpp"
#include "oor/model/cards/dynamics/frfFlexibleConnection/FrfFlexibleConnectionTable.hpp"
#include "oor/model/cards/dynamics/frfReleasedDofs/FrfReleasedDofsTable.hpp"
#include "oor/model/cards/dynamics/frfSinglePointConstr/FrfSinglePointConstrTable.hpp"
#include "oor/model/cards/dynamics/heatShellNodalLoad/HeatShellNodalLoadTable.hpp"
#include "oor/model/cards/dynamics/hybridDamping/HybridDampingTable.hpp"
#include "oor/model/cards/dynamics/hybridDampingRotorOptions/HybridDampingRotorOptionsTable.hpp"
#include "oor/model/cards/dynamics/initialElemValues/InitialElemValuesTable.hpp"
#include "oor/model/cards/dynamics/initialValuesUserRoutine/InitialValuesUserRoutineTable.hpp"
#include "oor/model/cards/dynamics/initialVelocityField/InitialVelocityFieldTable.hpp"
#include "oor/model/cards/dynamics/lanczosEigenMethod/LanczosEigenMethodTable.hpp"
#include "oor/model/cards/dynamics/nonlinearNegativePowerLoad/NonlinearNegativePowerLoadTable.hpp"
#include "oor/model/cards/dynamics/nonlinearPositivePowerLoad/NonlinearPositivePowerLoadTable.hpp"
#include "oor/model/cards/dynamics/nonlinearProductLoad/NonlinearProductLoadTable.hpp"
#include "oor/model/cards/dynamics/nonlinearTableLoad/NonlinearTableLoadTable.hpp"
#include "oor/model/cards/dynamics/randomSpectralDensity/RandomSpectralDensityTable.hpp"
#include "oor/model/cards/dynamics/randomTimeLags/RandomTimeLagsTable.hpp"
#include "oor/model/cards/dynamics/realEigenMethod/RealEigenMethodTable.hpp"
#include "oor/model/cards/dynamics/rotorHybridDamping/RotorHybridDampingTable.hpp"
#include "oor/model/cards/dynamics/rotorUnbalanceLoad/RotorUnbalanceLoadTable.hpp"
#include "oor/model/cards/dynamics/transferFunction/TransferFunctionTable.hpp"
#include "oor/model/cards/dynamics/transientFormulaLoad/TransientFormulaLoadTable.hpp"
#include "oor/model/cards/dynamics/transientInitialCondition/TransientInitialConditionTable.hpp"
#include "oor/model/cards/dynamics/transientTableLoad/TransientTableLoadTable.hpp"
#include "oor/model/cards/loads/LoadClosureSupport.hpp"
#include "oor/query/providers/ColumnExport.hpp"

namespace oor::query::column_export
{

void registerDynamicsColumns(StoredColumnCatalogue& catalogue)
{
    {
        using model::AcousticSourceLoadTable;
        const std::uint16_t type = model::typeIndexOf<AcousticSourceLoadTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AcousticSourceLoadTable>().idColumn()); });
        registerColumn(catalogue, type, "excitationId", [](const auto& model)
                       { return exportColumn(model->template table<AcousticSourceLoadTable>().excitationIdColumn()); });
        registerColumn(catalogue, type, "delayId", [](const auto& model)
                       { return exportColumn(model->template table<AcousticSourceLoadTable>().delayIdColumn()); });
        registerColumn(catalogue, type, "delay", [](const auto& model)
                       { return exportColumn(model->template table<AcousticSourceLoadTable>().delayColumn()); });
        registerColumn(catalogue, type, "phaseId", [](const auto& model)
                       { return exportColumn(model->template table<AcousticSourceLoadTable>().phaseIdColumn()); });
        registerColumn(catalogue, type, "phase", [](const auto& model)
                       { return exportColumn(model->template table<AcousticSourceLoadTable>().phaseColumn()); });
        registerColumn(catalogue, type, "powerTableId", [](const auto& model)
                       { return exportColumn(model->template table<AcousticSourceLoadTable>().powerTableIdColumn()); });
        registerColumn(catalogue, type, "power", [](const auto& model)
                       { return exportColumn(model->template table<AcousticSourceLoadTable>().powerColumn()); });
        registerColumn(catalogue, type, "density", [](const auto& model)
                       { return exportColumn(model->template table<AcousticSourceLoadTable>().densityColumn()); });
        registerColumn(catalogue, type, "bulkModulus", [](const auto& model)
                       { return exportColumn(model->template table<AcousticSourceLoadTable>().bulkModulusColumn()); });
    }
    {
        using model::HybridDampingRotorOptionsTable;
        const std::uint16_t type = model::typeIndexOf<HybridDampingRotorOptionsTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<HybridDampingRotorOptionsTable>().idColumn()); });
    }
    {
        using model::DynamicLoadScaleTable;
        const std::uint16_t type = model::typeIndexOf<DynamicLoadScaleTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadScaleTable>().idColumn()); });
        registerColumn(catalogue, type, "points", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadScaleTable>().pointsColumn()); });
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadScaleTable>().componentsColumn()); });
        registerColumn(catalogue, type, "scaleFactors", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadScaleTable>().scaleFactorsColumn()); });
    }
    {
        using model::DynamicLoadDelayTable;
        const std::uint16_t type = model::typeIndexOf<DynamicLoadDelayTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadDelayTable>().idColumn()); });
        registerColumn(catalogue, type, "points", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadDelayTable>().pointsColumn()); });
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadDelayTable>().componentsColumn()); });
        registerColumn(catalogue, type, "delays", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadDelayTable>().delaysColumn()); });
    }
    {
        using model::DynamicLoadCombinationTable;
        const std::uint16_t type = model::typeIndexOf<DynamicLoadCombinationTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadCombinationTable>().idColumn()); });
        registerColumn(
            catalogue, type, "scaleFactor", [](const auto& model)
            { return exportColumn(model->template table<DynamicLoadCombinationTable>().scaleFactorColumn()); });
        registerColumn(catalogue, type, "termScaleFactors",
                       [](const auto& model)
                       {
                           return exportVariableColumn(
                               model->template table<DynamicLoadCombinationTable>().termScaleFactorsColumn());
                       });
        registerColumn(catalogue, type, "termLoadSetIds",
                       [](const auto& model)
                       {
                           return exportVariableColumn(
                               model->template table<DynamicLoadCombinationTable>().termLoadSetIdsColumn());
                       });
    }
    {
        using model::DynamicLoadPhaseTable;
        const std::uint16_t type = model::typeIndexOf<DynamicLoadPhaseTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadPhaseTable>().idColumn()); });
        registerColumn(catalogue, type, "points", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadPhaseTable>().pointsColumn()); });
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadPhaseTable>().componentsColumn()); });
        registerColumn(catalogue, type, "phaseAngles", [](const auto& model)
                       { return exportColumn(model->template table<DynamicLoadPhaseTable>().phaseAnglesColumn()); });
    }
    {
        using model::BucklingEigenMethodTable;
        const std::uint16_t type = model::typeIndexOf<BucklingEigenMethodTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<BucklingEigenMethodTable>().idColumn()); });
        registerColumn(catalogue, type, "method", [](const auto& model)
                       { return exportColumn(model->template table<BucklingEigenMethodTable>().methodColumn()); });
        registerColumn(
            catalogue, type, "lowerEigenvalue", [](const auto& model)
            { return exportColumn(model->template table<BucklingEigenMethodTable>().lowerEigenvalueColumn()); });
        registerColumn(
            catalogue, type, "upperEigenvalue", [](const auto& model)
            { return exportColumn(model->template table<BucklingEigenMethodTable>().upperEigenvalueColumn()); });
        registerColumn(
            catalogue, type, "estimatedModeCount", [](const auto& model)
            { return exportColumn(model->template table<BucklingEigenMethodTable>().estimatedModeCountColumn()); });
        registerColumn(
            catalogue, type, "desiredPositiveModeCount",
            [](const auto& model)
            {
                return exportColumn(model->template table<BucklingEigenMethodTable>().desiredPositiveModeCountColumn());
            });
        registerColumn(
            catalogue, type, "desiredNegativeModeCount",
            [](const auto& model)
            {
                return exportColumn(model->template table<BucklingEigenMethodTable>().desiredNegativeModeCountColumn());
            });
        registerColumn(catalogue, type, "norm", [](const auto& model)
                       { return exportColumn(model->template table<BucklingEigenMethodTable>().normColumn()); });
        registerColumn(catalogue, type, "normNode", [](const auto& model)
                       { return exportColumn(model->template table<BucklingEigenMethodTable>().normNodeColumn()); });
        registerColumn(
            catalogue, type, "normComponent", [](const auto& model)
            { return exportColumn(model->template table<BucklingEigenMethodTable>().normComponentColumn()); });
    }
    {
        using model::ComplexEigenMethodTable;
        const std::uint16_t type = model::typeIndexOf<ComplexEigenMethodTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<ComplexEigenMethodTable>().idColumn()); });
        registerColumn(catalogue, type, "methodName", [](const auto& model)
                       { return exportColumn(model->template table<ComplexEigenMethodTable>().methodNameColumn()); });
        registerColumn(catalogue, type, "norm", [](const auto& model)
                       { return exportColumn(model->template table<ComplexEigenMethodTable>().normColumn()); });
        registerColumn(catalogue, type, "normNode", [](const auto& model)
                       { return exportColumn(model->template table<ComplexEigenMethodTable>().normNodeColumn()); });
        registerColumn(
            catalogue, type, "normComponent", [](const auto& model)
            { return exportColumn(model->template table<ComplexEigenMethodTable>().normComponentColumn()); });
        registerColumn(
            catalogue, type, "convergenceTolerance", [](const auto& model)
            { return exportColumn(model->template table<ComplexEigenMethodTable>().convergenceToleranceColumn()); });
        registerColumn(
            catalogue, type, "desiredModeCount0", [](const auto& model)
            { return exportColumn(model->template table<ComplexEigenMethodTable>().desiredModeCount0Column()); });
        registerColumn(
            catalogue, type, "alphaA", [](const auto& model)
            { return exportVariableColumn(model->template table<ComplexEigenMethodTable>().alphaAColumn()); });
        registerColumn(
            catalogue, type, "omegaA", [](const auto& model)
            { return exportVariableColumn(model->template table<ComplexEigenMethodTable>().omegaAColumn()); });
        registerColumn(
            catalogue, type, "alphaB", [](const auto& model)
            { return exportVariableColumn(model->template table<ComplexEigenMethodTable>().alphaBColumn()); });
        registerColumn(
            catalogue, type, "omegaB", [](const auto& model)
            { return exportVariableColumn(model->template table<ComplexEigenMethodTable>().omegaBColumn()); });
        registerColumn(
            catalogue, type, "regionWidth", [](const auto& model)
            { return exportVariableColumn(model->template table<ComplexEigenMethodTable>().regionWidthColumn()); });
        registerColumn(catalogue, type, "estimatedModeCount",
                       [](const auto& model)
                       {
                           return exportVariableColumn(
                               model->template table<ComplexEigenMethodTable>().estimatedModeCountColumn());
                       });
        registerColumn(
            catalogue, type, "maximumBlockSize",
            [](const auto& model)
            {
                return exportVariableColumn(model->template table<ComplexEigenMethodTable>().maximumBlockSizeColumn());
            });
        registerColumn(
            catalogue, type, "initialBlockSize",
            [](const auto& model)
            {
                return exportVariableColumn(model->template table<ComplexEigenMethodTable>().initialBlockSizeColumn());
            });
        registerColumn(
            catalogue, type, "solveInterval", [](const auto& model)
            { return exportVariableColumn(model->template table<ComplexEigenMethodTable>().solveIntervalColumn()); });
        registerColumn(
            catalogue, type, "desiredModeCount",
            [](const auto& model)
            {
                return exportVariableColumn(model->template table<ComplexEigenMethodTable>().desiredModeCountColumn());
            });
    }
    {
        using model::ComplexEigenPolesTable;
        const std::uint16_t type = model::typeIndexOf<ComplexEigenPolesTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<ComplexEigenPolesTable>().idColumn()); });
        registerColumn(catalogue, type, "realPart1", [](const auto& model)
                       { return exportColumn(model->template table<ComplexEigenPolesTable>().realPart1Column()); });
        registerColumn(
            catalogue, type, "imaginaryPart1", [](const auto& model)
            { return exportColumn(model->template table<ComplexEigenPolesTable>().imaginaryPart1Column()); });
        registerColumn(catalogue, type, "multiplicity1", [](const auto& model)
                       { return exportColumn(model->template table<ComplexEigenPolesTable>().multiplicity1Column()); });
        registerColumn(catalogue, type, "realPart2", [](const auto& model)
                       { return exportColumn(model->template table<ComplexEigenPolesTable>().realPart2Column()); });
        registerColumn(
            catalogue, type, "imaginaryPart2", [](const auto& model)
            { return exportColumn(model->template table<ComplexEigenPolesTable>().imaginaryPart2Column()); });
        registerColumn(catalogue, type, "multiplicity2", [](const auto& model)
                       { return exportColumn(model->template table<ComplexEigenPolesTable>().multiplicity2Column()); });
    }
    {
        using model::RealEigenMethodTable;
        const std::uint16_t type = model::typeIndexOf<RealEigenMethodTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<RealEigenMethodTable>().idColumn()); });
        registerColumn(catalogue, type, "method", [](const auto& model)
                       { return exportColumn(model->template table<RealEigenMethodTable>().methodColumn()); });
        registerColumn(catalogue, type, "frequency1", [](const auto& model)
                       { return exportColumn(model->template table<RealEigenMethodTable>().frequency1Column()); });
        registerColumn(catalogue, type, "frequency2", [](const auto& model)
                       { return exportColumn(model->template table<RealEigenMethodTable>().frequency2Column()); });
        registerColumn(
            catalogue, type, "estimatedModeCount", [](const auto& model)
            { return exportColumn(model->template table<RealEigenMethodTable>().estimatedModeCountColumn()); });
        registerColumn(
            catalogue, type, "desiredModeCount", [](const auto& model)
            { return exportColumn(model->template table<RealEigenMethodTable>().desiredModeCountColumn()); });
        registerColumn(catalogue, type, "normalization", [](const auto& model)
                       { return exportColumn(model->template table<RealEigenMethodTable>().normalizationColumn()); });
        registerColumn(catalogue, type, "normNode", [](const auto& model)
                       { return exportColumn(model->template table<RealEigenMethodTable>().normNodeColumn()); });
        registerColumn(catalogue, type, "normComponent", [](const auto& model)
                       { return exportColumn(model->template table<RealEigenMethodTable>().normComponentColumn()); });
    }
    {
        using model::LanczosEigenMethodTable;
        const std::uint16_t type = model::typeIndexOf<LanczosEigenMethodTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<LanczosEigenMethodTable>().idColumn()); });
        registerColumn(
            catalogue, type, "lowerFrequency", [](const auto& model)
            { return exportColumn(model->template table<LanczosEigenMethodTable>().lowerFrequencyColumn()); });
        registerColumn(
            catalogue, type, "upperFrequency", [](const auto& model)
            { return exportColumn(model->template table<LanczosEigenMethodTable>().upperFrequencyColumn()); });
        registerColumn(
            catalogue, type, "desiredModeCount", [](const auto& model)
            { return exportColumn(model->template table<LanczosEigenMethodTable>().desiredModeCountColumn()); });
        registerColumn(catalogue, type, "messageLevel", [](const auto& model)
                       { return exportColumn(model->template table<LanczosEigenMethodTable>().messageLevelColumn()); });
        registerColumn(catalogue, type, "maximumSet", [](const auto& model)
                       { return exportColumn(model->template table<LanczosEigenMethodTable>().maximumSetColumn()); });
        registerColumn(catalogue, type, "shiftScale", [](const auto& model)
                       { return exportColumn(model->template table<LanczosEigenMethodTable>().shiftScaleColumn()); });
        registerColumn(catalogue, type, "norm", [](const auto& model)
                       { return exportColumn(model->template table<LanczosEigenMethodTable>().normColumn()); });
        registerColumn(catalogue, type, "alpha", [](const auto& model)
                       { return exportColumn(model->template table<LanczosEigenMethodTable>().alphaColumn()); });
        registerColumn(
            catalogue, type, "frequencySegmentCount", [](const auto& model)
            { return exportColumn(model->template table<LanczosEigenMethodTable>().frequencySegmentCountColumn()); });
        registerColumn(catalogue, type, "segmentFrequencies",
                       [](const auto& model)
                       {
                           return exportVariableColumn(
                               model->template table<LanczosEigenMethodTable>().segmentFrequenciesColumn());
                       });
    }
    {
        using model::FrfAssemblyLoadDelayTable;
        const std::uint16_t type = model::typeIndexOf<FrfAssemblyLoadDelayTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FrfAssemblyLoadDelayTable>().idColumn()); });
        registerColumn(
            catalogue, type, "frfComponentId", [](const auto& model)
            { return exportColumn(model->template table<FrfAssemblyLoadDelayTable>().frfComponentIdColumn()); });
        registerColumn(
            catalogue, type, "frfComponentName", [](const auto& model)
            { return exportTextColumn(model->template table<FrfAssemblyLoadDelayTable>().frfComponentNameColumn()); });
        registerColumn(catalogue, type, "pointId", [](const auto& model)
                       { return exportColumn(model->template table<FrfAssemblyLoadDelayTable>().pointIdColumn()); });
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<FrfAssemblyLoadDelayTable>().componentsColumn()); });
        registerColumn(catalogue, type, "delay", [](const auto& model)
                       { return exportColumn(model->template table<FrfAssemblyLoadDelayTable>().delayColumn()); });
    }
    {
        using model::FrfAssemblyLoadScaleTable;
        const std::uint16_t type = model::typeIndexOf<FrfAssemblyLoadScaleTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FrfAssemblyLoadScaleTable>().idColumn()); });
        registerColumn(
            catalogue, type, "frfComponentId", [](const auto& model)
            { return exportColumn(model->template table<FrfAssemblyLoadScaleTable>().frfComponentIdColumn()); });
        registerColumn(
            catalogue, type, "frfComponentName", [](const auto& model)
            { return exportTextColumn(model->template table<FrfAssemblyLoadScaleTable>().frfComponentNameColumn()); });
        registerColumn(catalogue, type, "pointId", [](const auto& model)
                       { return exportColumn(model->template table<FrfAssemblyLoadScaleTable>().pointIdColumn()); });
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<FrfAssemblyLoadScaleTable>().componentsColumn()); });
        registerColumn(
            catalogue, type, "scaleFactor", [](const auto& model)
            { return exportColumn(model->template table<FrfAssemblyLoadScaleTable>().scaleFactorColumn()); });
    }
    {
        using model::FrfAssemblyLoadPhaseTable;
        const std::uint16_t type = model::typeIndexOf<FrfAssemblyLoadPhaseTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FrfAssemblyLoadPhaseTable>().idColumn()); });
        registerColumn(
            catalogue, type, "frfComponentId", [](const auto& model)
            { return exportColumn(model->template table<FrfAssemblyLoadPhaseTable>().frfComponentIdColumn()); });
        registerColumn(
            catalogue, type, "frfComponentName", [](const auto& model)
            { return exportTextColumn(model->template table<FrfAssemblyLoadPhaseTable>().frfComponentNameColumn()); });
        registerColumn(catalogue, type, "pointId", [](const auto& model)
                       { return exportColumn(model->template table<FrfAssemblyLoadPhaseTable>().pointIdColumn()); });
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<FrfAssemblyLoadPhaseTable>().componentsColumn()); });
        registerColumn(catalogue, type, "phase", [](const auto& model)
                       { return exportColumn(model->template table<FrfAssemblyLoadPhaseTable>().phaseColumn()); });
    }
    {
        using model::FreqListTable;
        const std::uint16_t type = model::typeIndexOf<FreqListTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FreqListTable>().idColumn()); });
        registerColumn(catalogue, type, "frequencies", [](const auto& model)
                       { return exportVariableColumn(model->template table<FreqListTable>().frequenciesColumn()); });
    }
    {
        using model::FreqLinearStepsTable;
        const std::uint16_t type = model::typeIndexOf<FreqLinearStepsTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FreqLinearStepsTable>().idColumn()); });
        registerColumn(catalogue, type, "frequency1", [](const auto& model)
                       { return exportColumn(model->template table<FreqLinearStepsTable>().frequency1Column()); });
        registerColumn(
            catalogue, type, "frequencyIncrement", [](const auto& model)
            { return exportColumn(model->template table<FreqLinearStepsTable>().frequencyIncrementColumn()); });
        registerColumn(catalogue, type, "incrementCount", [](const auto& model)
                       { return exportColumn(model->template table<FreqLinearStepsTable>().incrementCountColumn()); });
    }
    {
        using model::FreqLogStepsTable;
        const std::uint16_t type = model::typeIndexOf<FreqLogStepsTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FreqLogStepsTable>().idColumn()); });
        registerColumn(catalogue, type, "frequency1", [](const auto& model)
                       { return exportColumn(model->template table<FreqLogStepsTable>().frequency1Column()); });
        registerColumn(catalogue, type, "frequency2", [](const auto& model)
                       { return exportColumn(model->template table<FreqLogStepsTable>().frequency2Column()); });
        registerColumn(catalogue, type, "intervalCount", [](const auto& model)
                       { return exportColumn(model->template table<FreqLogStepsTable>().intervalCountColumn()); });
    }
    {
        using model::FreqBetweenModesTable;
        const std::uint16_t type = model::typeIndexOf<FreqBetweenModesTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FreqBetweenModesTable>().idColumn()); });
        registerColumn(catalogue, type, "frequency1", [](const auto& model)
                       { return exportColumn(model->template table<FreqBetweenModesTable>().frequency1Column()); });
        registerColumn(catalogue, type, "frequency2", [](const auto& model)
                       { return exportColumn(model->template table<FreqBetweenModesTable>().frequency2Column()); });
        registerColumn(catalogue, type, "kind", [](const auto& model)
                       { return exportColumn(model->template table<FreqBetweenModesTable>().kindColumn()); });
        registerColumn(catalogue, type, "frequencyCount", [](const auto& model)
                       { return exportColumn(model->template table<FreqBetweenModesTable>().frequencyCountColumn()); });
        registerColumn(catalogue, type, "clustering", [](const auto& model)
                       { return exportColumn(model->template table<FreqBetweenModesTable>().clusteringColumn()); });
    }
    {
        using model::FreqSpreadAroundModesTable;
        const std::uint16_t type = model::typeIndexOf<FreqSpreadAroundModesTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FreqSpreadAroundModesTable>().idColumn()); });
        registerColumn(
            catalogue, type, "frequency1", [](const auto& model)
            { return exportColumn(model->template table<FreqSpreadAroundModesTable>().frequency1Column()); });
        registerColumn(
            catalogue, type, "frequency2", [](const auto& model)
            { return exportColumn(model->template table<FreqSpreadAroundModesTable>().frequency2Column()); });
        registerColumn(
            catalogue, type, "frequencySpread", [](const auto& model)
            { return exportColumn(model->template table<FreqSpreadAroundModesTable>().frequencySpreadColumn()); });
        registerColumn(
            catalogue, type, "frequencyCount", [](const auto& model)
            { return exportColumn(model->template table<FreqSpreadAroundModesTable>().frequencyCountColumn()); });
    }
    {
        using model::FreqModeFractionsTable;
        const std::uint16_t type = model::typeIndexOf<FreqModeFractionsTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FreqModeFractionsTable>().idColumn()); });
        registerColumn(catalogue, type, "frequency1", [](const auto& model)
                       { return exportColumn(model->template table<FreqModeFractionsTable>().frequency1Column()); });
        registerColumn(catalogue, type, "frequency2", [](const auto& model)
                       { return exportColumn(model->template table<FreqModeFractionsTable>().frequency2Column()); });
        registerColumn(
            catalogue, type, "fractions", [](const auto& model)
            { return exportVariableColumn(model->template table<FreqModeFractionsTable>().fractionsColumn()); });
    }
    {
        using model::FrfComponentTable;
        const std::uint16_t type = model::typeIndexOf<FrfComponentTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FrfComponentTable>().idColumn()); });
        registerColumn(catalogue, type, "componentName", [](const auto& model)
                       { return exportTextColumn(model->template table<FrfComponentTable>().nameColumn()); });
        registerColumn(catalogue, type, "medium", [](const auto& model)
                       { return exportColumn(model->template table<FrfComponentTable>().mediumColumn()); });
        registerColumn(catalogue, type, "unitNumber", [](const auto& model)
                       { return exportColumn(model->template table<FrfComponentTable>().unitNumberColumn()); });
        registerColumn(catalogue, type, "lengthScaleFactor", [](const auto& model)
                       { return exportColumn(model->template table<FrfComponentTable>().lengthScaleFactorColumn()); });
        registerColumn(catalogue, type, "forceScaleFactor", [](const auto& model)
                       { return exportColumn(model->template table<FrfComponentTable>().forceScaleFactorColumn()); });
    }
    {
        using model::FrfConnectionTable;
        const std::uint16_t type = model::typeIndexOf<FrfConnectionTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FrfConnectionTable>().idColumn()); });
    }
    {
        using model::FrfFlexibleConnectionTable;
        const std::uint16_t type = model::typeIndexOf<FrfFlexibleConnectionTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FrfFlexibleConnectionTable>().idColumn()); });
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<FrfFlexibleConnectionTable>().componentColumn()); });
    }
    {
        using model::FrfReleasedDofsTable;
        const std::uint16_t type = model::typeIndexOf<FrfReleasedDofsTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FrfReleasedDofsTable>().idColumn()); });
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<FrfReleasedDofsTable>().componentsColumn()); });
    }
    {
        using model::FrfSinglePointConstrTable;
        const std::uint16_t type = model::typeIndexOf<FrfSinglePointConstrTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FrfSinglePointConstrTable>().idColumn()); });
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<FrfSinglePointConstrTable>().componentsColumn()); });
    }
    {
        using model::FrfExcitationDofTable;
        const std::uint16_t type = model::typeIndexOf<FrfExcitationDofTable>();
        registerColumn(catalogue, type, "pointId", [](const auto& model)
                       { return exportColumn(model->template table<FrfExcitationDofTable>().pointIdColumn()); });
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<FrfExcitationDofTable>().componentColumn()); });
        registerColumn(catalogue, type, "entryLabel", [](const auto& model)
                       { return exportTextColumn(model->template table<FrfExcitationDofTable>().entryLabelColumn()); });
    }
    {
        using model::FrfExcitationDofListTable;
        const std::uint16_t type = model::typeIndexOf<FrfExcitationDofListTable>();
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<FrfExcitationDofListTable>().componentColumn()); });
        registerColumn(
            catalogue, type, "runs", [](const auto& model)
            { return exportVariableColumn(model->template table<FrfExcitationDofListTable>().runsColumn()); });
    }
    {
        using model::HybridDampingTable;
        const std::uint16_t type = model::typeIndexOf<HybridDampingTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<HybridDampingTable>().idColumn()); });
    }
    {
        using model::NonlinearTableLoadTable;
        const std::uint16_t type = model::typeIndexOf<NonlinearTableLoadTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearTableLoadTable>().idColumn()); });
        registerColumn(catalogue, type, "nodeI", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearTableLoadTable>().nodeIColumn()); });
        registerColumn(catalogue, type, "componentsI", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearTableLoadTable>().componentsIColumn()); });
        registerColumn(catalogue, type, "scaleFactor", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearTableLoadTable>().scaleFactorColumn()); });
        registerColumn(catalogue, type, "nodeJ", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearTableLoadTable>().nodeJColumn()); });
        registerColumn(catalogue, type, "componentsJ", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearTableLoadTable>().componentsJColumn()); });
        registerColumn(catalogue, type, "tableId", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearTableLoadTable>().tableIdColumn()); });
    }
    {
        using model::NonlinearProductLoadTable;
        const std::uint16_t type = model::typeIndexOf<NonlinearProductLoadTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearProductLoadTable>().idColumn()); });
        registerColumn(catalogue, type, "nodeI", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearProductLoadTable>().nodeIColumn()); });
        registerColumn(
            catalogue, type, "componentsI", [](const auto& model)
            { return exportColumn(model->template table<NonlinearProductLoadTable>().componentsIColumn()); });
        registerColumn(
            catalogue, type, "scaleFactor", [](const auto& model)
            { return exportColumn(model->template table<NonlinearProductLoadTable>().scaleFactorColumn()); });
        registerColumn(catalogue, type, "nodeJ", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearProductLoadTable>().nodeJColumn()); });
        registerColumn(
            catalogue, type, "componentsJ", [](const auto& model)
            { return exportColumn(model->template table<NonlinearProductLoadTable>().componentsJColumn()); });
        registerColumn(catalogue, type, "nodeK", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearProductLoadTable>().nodeKColumn()); });
        registerColumn(
            catalogue, type, "componentsK", [](const auto& model)
            { return exportColumn(model->template table<NonlinearProductLoadTable>().componentsKColumn()); });
    }
    {
        using model::NonlinearPositivePowerLoadTable;
        const std::uint16_t type = model::typeIndexOf<NonlinearPositivePowerLoadTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearPositivePowerLoadTable>().idColumn()); });
        registerColumn(
            catalogue, type, "nodeI", [](const auto& model)
            { return exportColumn(model->template table<NonlinearPositivePowerLoadTable>().nodeIColumn()); });
        registerColumn(
            catalogue, type, "componentsI", [](const auto& model)
            { return exportColumn(model->template table<NonlinearPositivePowerLoadTable>().componentsIColumn()); });
        registerColumn(
            catalogue, type, "scaleFactor", [](const auto& model)
            { return exportColumn(model->template table<NonlinearPositivePowerLoadTable>().scaleFactorColumn()); });
        registerColumn(
            catalogue, type, "nodeJ", [](const auto& model)
            { return exportColumn(model->template table<NonlinearPositivePowerLoadTable>().nodeJColumn()); });
        registerColumn(
            catalogue, type, "componentsJ", [](const auto& model)
            { return exportColumn(model->template table<NonlinearPositivePowerLoadTable>().componentsJColumn()); });
        registerColumn(
            catalogue, type, "exponent", [](const auto& model)
            { return exportColumn(model->template table<NonlinearPositivePowerLoadTable>().exponentColumn()); });
    }
    {
        using model::NonlinearNegativePowerLoadTable;
        const std::uint16_t type = model::typeIndexOf<NonlinearNegativePowerLoadTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<NonlinearNegativePowerLoadTable>().idColumn()); });
        registerColumn(
            catalogue, type, "nodeI", [](const auto& model)
            { return exportColumn(model->template table<NonlinearNegativePowerLoadTable>().nodeIColumn()); });
        registerColumn(
            catalogue, type, "componentsI", [](const auto& model)
            { return exportColumn(model->template table<NonlinearNegativePowerLoadTable>().componentsIColumn()); });
        registerColumn(
            catalogue, type, "scaleFactor", [](const auto& model)
            { return exportColumn(model->template table<NonlinearNegativePowerLoadTable>().scaleFactorColumn()); });
        registerColumn(
            catalogue, type, "nodeJ", [](const auto& model)
            { return exportColumn(model->template table<NonlinearNegativePowerLoadTable>().nodeJColumn()); });
        registerColumn(
            catalogue, type, "componentsJ", [](const auto& model)
            { return exportColumn(model->template table<NonlinearNegativePowerLoadTable>().componentsJColumn()); });
        registerColumn(
            catalogue, type, "exponent", [](const auto& model)
            { return exportColumn(model->template table<NonlinearNegativePowerLoadTable>().exponentColumn()); });
    }
    {
        using model::RandomSpectralDensityTable;
        const std::uint16_t type = model::typeIndexOf<RandomSpectralDensityTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<RandomSpectralDensityTable>().idColumn()); });
        registerColumn(catalogue, type, "subcaseJ", [](const auto& model)
                       { return exportColumn(model->template table<RandomSpectralDensityTable>().subcaseJColumn()); });
        registerColumn(catalogue, type, "subcaseK", [](const auto& model)
                       { return exportColumn(model->template table<RandomSpectralDensityTable>().subcaseKColumn()); });
        registerColumn(catalogue, type, "realPart", [](const auto& model)
                       { return exportColumn(model->template table<RandomSpectralDensityTable>().realPartColumn()); });
        registerColumn(
            catalogue, type, "imaginaryPart", [](const auto& model)
            { return exportColumn(model->template table<RandomSpectralDensityTable>().imaginaryPartColumn()); });
        registerColumn(catalogue, type, "tableId", [](const auto& model)
                       { return exportColumn(model->template table<RandomSpectralDensityTable>().tableIdColumn()); });
    }
    {
        using model::RandomTimeLagsTable;
        const std::uint16_t type = model::typeIndexOf<RandomTimeLagsTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<RandomTimeLagsTable>().idColumn()); });
        registerColumn(catalogue, type, "count", [](const auto& model)
                       { return exportColumn(model->template table<RandomTimeLagsTable>().countColumn()); });
        registerColumn(catalogue, type, "startTime", [](const auto& model)
                       { return exportColumn(model->template table<RandomTimeLagsTable>().startTimeColumn()); });
        registerColumn(catalogue, type, "maximumTime", [](const auto& model)
                       { return exportColumn(model->template table<RandomTimeLagsTable>().maximumTimeColumn()); });
    }
    {
        using model::FreqResponseLoadRealImagTable;
        const std::uint16_t type = model::typeIndexOf<FreqResponseLoadRealImagTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<FreqResponseLoadRealImagTable>().idColumn()); });
        registerColumn(
            catalogue, type, "excitationId", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadRealImagTable>().excitationIdColumn()); });
        registerColumn(
            catalogue, type, "delayId", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadRealImagTable>().delayIdColumn()); });
        registerColumn(catalogue, type, "delay", [](const auto& model)
                       { return exportColumn(model->template table<FreqResponseLoadRealImagTable>().delayColumn()); });
        registerColumn(
            catalogue, type, "phaseId", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadRealImagTable>().phaseIdColumn()); });
        registerColumn(catalogue, type, "phase", [](const auto& model)
                       { return exportColumn(model->template table<FreqResponseLoadRealImagTable>().phaseColumn()); });
        registerColumn(
            catalogue, type, "realTableId", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadRealImagTable>().realTableIdColumn()); });
        registerColumn(
            catalogue, type, "realValue", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadRealImagTable>().realValueColumn()); });
        registerColumn(
            catalogue, type, "imaginaryTableId", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadRealImagTable>().imaginaryTableIdColumn()); });
        registerColumn(
            catalogue, type, "imaginaryValue", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadRealImagTable>().imaginaryValueColumn()); });
        registerColumn(catalogue, type, "kind", [](const auto& model)
                       { return exportColumn(model->template table<FreqResponseLoadRealImagTable>().kindColumn()); });
    }
    {
        using model::FreqResponseLoadAmplitudePhaseTable;
        const std::uint16_t type = model::typeIndexOf<FreqResponseLoadAmplitudePhaseTable>();
        registerColumn(
            catalogue, type, "id", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadAmplitudePhaseTable>().idColumn()); });
        registerColumn(
            catalogue, type, "excitationId",
            [](const auto& model)
            {
                return exportColumn(model->template table<FreqResponseLoadAmplitudePhaseTable>().excitationIdColumn());
            });
        registerColumn(
            catalogue, type, "delayId", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadAmplitudePhaseTable>().delayIdColumn()); });
        registerColumn(
            catalogue, type, "delay", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadAmplitudePhaseTable>().delayColumn()); });
        registerColumn(
            catalogue, type, "phaseId", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadAmplitudePhaseTable>().phaseIdColumn()); });
        registerColumn(
            catalogue, type, "phase", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadAmplitudePhaseTable>().phaseColumn()); });
        registerColumn(catalogue, type, "amplitudeTableId",
                       [](const auto& model)
                       {
                           return exportColumn(
                               model->template table<FreqResponseLoadAmplitudePhaseTable>().amplitudeTableIdColumn());
                       });
        registerColumn(
            catalogue, type, "amplitude", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadAmplitudePhaseTable>().amplitudeColumn()); });
        registerColumn(
            catalogue, type, "phaseTableId",
            [](const auto& model)
            {
                return exportColumn(model->template table<FreqResponseLoadAmplitudePhaseTable>().phaseTableIdColumn());
            });
        registerColumn(
            catalogue, type, "phaseAngle", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadAmplitudePhaseTable>().phaseAngleColumn()); });
        registerColumn(
            catalogue, type, "kind", [](const auto& model)
            { return exportColumn(model->template table<FreqResponseLoadAmplitudePhaseTable>().kindColumn()); });
    }
    {
        using model::RotorHybridDampingTable;
        const std::uint16_t type = model::typeIndexOf<RotorHybridDampingTable>();
        registerColumn(catalogue, type, "pairCount", [](const auto& model)
                       { return exportColumn(model->template table<RotorHybridDampingTable>().pairCountColumn()); });
    }
    {
        using model::HeatShellNodalLoadTable;
        const std::uint16_t type = model::typeIndexOf<HeatShellNodalLoadTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<HeatShellNodalLoadTable>().idColumn()); });
        registerColumn(catalogue, type, "node", [](const auto& model)
                       { return exportVariableColumn(model->template table<HeatShellNodalLoadTable>().nodeColumn()); });
        registerColumn(
            catalogue, type, "components", [](const auto& model)
            { return exportVariableColumn(model->template table<HeatShellNodalLoadTable>().componentsColumn()); });
        registerColumn(
            catalogue, type, "power", [](const auto& model)
            { return exportVariableColumn(model->template table<HeatShellNodalLoadTable>().powerColumn()); });
    }
    {
        using model::TransferFunctionTable;
        const std::uint16_t type = model::typeIndexOf<TransferFunctionTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TransferFunctionTable>().idColumn()); });
        registerColumn(catalogue, type, "nodeD", [](const auto& model)
                       { return exportColumn(model->template table<TransferFunctionTable>().nodeDColumn()); });
        registerColumn(catalogue, type, "componentsD", [](const auto& model)
                       { return exportColumn(model->template table<TransferFunctionTable>().componentsDColumn()); });
        registerColumn(catalogue, type, "coefficientB0", [](const auto& model)
                       { return exportColumn(model->template table<TransferFunctionTable>().coefficientB0Column()); });
        registerColumn(catalogue, type, "coefficientB1", [](const auto& model)
                       { return exportColumn(model->template table<TransferFunctionTable>().coefficientB1Column()); });
        registerColumn(catalogue, type, "coefficientB2", [](const auto& model)
                       { return exportColumn(model->template table<TransferFunctionTable>().coefficientB2Column()); });
        registerColumn(
            catalogue, type, "termNodes", [](const auto& model)
            { return exportVariableColumn(model->template table<TransferFunctionTable>().termNodesColumn()); });
        registerColumn(
            catalogue, type, "termComponents", [](const auto& model)
            { return exportVariableColumn(model->template table<TransferFunctionTable>().termComponentsColumn()); });
        registerColumn(
            catalogue, type, "coefficientsA0", [](const auto& model)
            { return exportVariableColumn(model->template table<TransferFunctionTable>().coefficientsA0Column()); });
        registerColumn(
            catalogue, type, "coefficientsA1", [](const auto& model)
            { return exportVariableColumn(model->template table<TransferFunctionTable>().coefficientsA1Column()); });
        registerColumn(
            catalogue, type, "coefficientsA2", [](const auto& model)
            { return exportVariableColumn(model->template table<TransferFunctionTable>().coefficientsA2Column()); });
    }
    {
        using model::TransientInitialConditionTable;
        const std::uint16_t type = model::typeIndexOf<TransientInitialConditionTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TransientInitialConditionTable>().idColumn()); });
        registerColumn(catalogue, type, "node", [](const auto& model)
                       { return exportColumn(model->template table<TransientInitialConditionTable>().nodeColumn()); });
        registerColumn(
            catalogue, type, "components", [](const auto& model)
            { return exportColumn(model->template table<TransientInitialConditionTable>().componentsColumn()); });
        registerColumn(catalogue, type, "initialDisplacement",
                       [](const auto& model)
                       {
                           return exportColumn(
                               model->template table<TransientInitialConditionTable>().initialDisplacementColumn());
                       });
        registerColumn(
            catalogue, type, "initialVelocity", [](const auto& model)
            { return exportColumn(model->template table<TransientInitialConditionTable>().initialVelocityColumn()); });
    }
    {
        using model::InitialVelocityFieldTable;
        const std::uint16_t type = model::typeIndexOf<InitialVelocityFieldTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<InitialVelocityFieldTable>().idColumn()); });
    }
    {
        using model::InitialElemValuesTable;
        const std::uint16_t type = model::typeIndexOf<InitialElemValuesTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<InitialElemValuesTable>().idColumn()); });
    }
    {
        using model::InitialValuesUserRoutineTable;
        const std::uint16_t type = model::typeIndexOf<InitialValuesUserRoutineTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<InitialValuesUserRoutineTable>().idColumn()); });
    }
    {
        using model::TransientTableLoadTable;
        const std::uint16_t type = model::typeIndexOf<TransientTableLoadTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TransientTableLoadTable>().idColumn()); });
        registerColumn(catalogue, type, "excitationId", [](const auto& model)
                       { return exportColumn(model->template table<TransientTableLoadTable>().excitationIdColumn()); });
        registerColumn(catalogue, type, "delayId", [](const auto& model)
                       { return exportColumn(model->template table<TransientTableLoadTable>().delayIdColumn()); });
        registerColumn(catalogue, type, "delay", [](const auto& model)
                       { return exportColumn(model->template table<TransientTableLoadTable>().delayColumn()); });
        registerColumn(catalogue, type, "kind", [](const auto& model)
                       { return exportColumn(model->template table<TransientTableLoadTable>().kindColumn()); });
        registerColumn(catalogue, type, "tableId", [](const auto& model)
                       { return exportColumn(model->template table<TransientTableLoadTable>().tableIdColumn()); });
        registerColumn(catalogue, type, "value", [](const auto& model)
                       { return exportColumn(model->template table<TransientTableLoadTable>().valueColumn()); });
        registerColumn(
            catalogue, type, "initialDisplacementFactor",
            [](const auto& model)
            {
                return exportColumn(model->template table<TransientTableLoadTable>().initialDisplacementFactorColumn());
            });
        registerColumn(
            catalogue, type, "initialVelocityFactor", [](const auto& model)
            { return exportColumn(model->template table<TransientTableLoadTable>().initialVelocityFactorColumn()); });
    }
    {
        using model::TransientFormulaLoadTable;
        const std::uint16_t type = model::typeIndexOf<TransientFormulaLoadTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TransientFormulaLoadTable>().idColumn()); });
        registerColumn(
            catalogue, type, "excitationId", [](const auto& model)
            { return exportColumn(model->template table<TransientFormulaLoadTable>().excitationIdColumn()); });
        registerColumn(catalogue, type, "delayId", [](const auto& model)
                       { return exportColumn(model->template table<TransientFormulaLoadTable>().delayIdColumn()); });
        registerColumn(catalogue, type, "delay", [](const auto& model)
                       { return exportColumn(model->template table<TransientFormulaLoadTable>().delayColumn()); });
        registerColumn(catalogue, type, "kind", [](const auto& model)
                       { return exportColumn(model->template table<TransientFormulaLoadTable>().kindColumn()); });
        registerColumn(catalogue, type, "time1", [](const auto& model)
                       { return exportColumn(model->template table<TransientFormulaLoadTable>().time1Column()); });
        registerColumn(catalogue, type, "time2", [](const auto& model)
                       { return exportColumn(model->template table<TransientFormulaLoadTable>().time2Column()); });
        registerColumn(catalogue, type, "frequency", [](const auto& model)
                       { return exportColumn(model->template table<TransientFormulaLoadTable>().frequencyColumn()); });
        registerColumn(catalogue, type, "phase", [](const auto& model)
                       { return exportColumn(model->template table<TransientFormulaLoadTable>().phaseColumn()); });
        registerColumn(
            catalogue, type, "coefficientC", [](const auto& model)
            { return exportColumn(model->template table<TransientFormulaLoadTable>().coefficientCColumn()); });
        registerColumn(catalogue, type, "exponentB", [](const auto& model)
                       { return exportColumn(model->template table<TransientFormulaLoadTable>().exponentBColumn()); });
        registerColumn(catalogue, type, "initialDisplacementFactor",
                       [](const auto& model)
                       {
                           return exportColumn(
                               model->template table<TransientFormulaLoadTable>().initialDisplacementFactorColumn());
                       });
        registerColumn(
            catalogue, type, "initialVelocityFactor", [](const auto& model)
            { return exportColumn(model->template table<TransientFormulaLoadTable>().initialVelocityFactorColumn()); });
    }
    {
        using model::RotorUnbalanceLoadTable;
        const std::uint16_t type = model::typeIndexOf<RotorUnbalanceLoadTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<RotorUnbalanceLoadTable>().idColumn()); });
        registerColumn(catalogue, type, "massTableId", [](const auto& model)
                       { return exportColumn(model->template table<RotorUnbalanceLoadTable>().massTableIdColumn()); });
        registerColumn(catalogue, type, "mass", [](const auto& model)
                       { return exportColumn(model->template table<RotorUnbalanceLoadTable>().massColumn()); });
        registerColumn(catalogue, type, "nodeId", [](const auto& model)
                       { return exportColumn(model->template table<RotorUnbalanceLoadTable>().nodeIdColumn()); });
        registerColumn(catalogue, type, "direction", [](const auto& model)
                       { return exportColumn(model->template table<RotorUnbalanceLoadTable>().directionColumn()); });
        registerColumn(
            catalogue, type, "radialOffsetTableId", [](const auto& model)
            { return exportColumn(model->template table<RotorUnbalanceLoadTable>().radialOffsetTableIdColumn()); });
        registerColumn(catalogue, type, "radialOffset", [](const auto& model)
                       { return exportColumn(model->template table<RotorUnbalanceLoadTable>().radialOffsetColumn()); });
        registerColumn(
            catalogue, type, "angularPosition", [](const auto& model)
            { return exportColumn(model->template table<RotorUnbalanceLoadTable>().angularPositionColumn()); });
        registerColumn(
            catalogue, type, "axialOffsetTableId", [](const auto& model)
            { return exportColumn(model->template table<RotorUnbalanceLoadTable>().axialOffsetTableIdColumn()); });
        registerColumn(catalogue, type, "axialOffset", [](const auto& model)
                       { return exportColumn(model->template table<RotorUnbalanceLoadTable>().axialOffsetColumn()); });
        registerColumn(
            catalogue, type, "startTimeOrFrequency", [](const auto& model)
            { return exportColumn(model->template table<RotorUnbalanceLoadTable>().startTimeOrFrequencyColumn()); });
        registerColumn(
            catalogue, type, "stopTimeOrFrequency", [](const auto& model)
            { return exportColumn(model->template table<RotorUnbalanceLoadTable>().stopTimeOrFrequencyColumn()); });
        registerColumn(
            catalogue, type, "correctionFlag", [](const auto& model)
            { return exportColumn(model->template table<RotorUnbalanceLoadTable>().correctionFlagColumn()); });
    }
}

} // namespace oor::query::column_export
