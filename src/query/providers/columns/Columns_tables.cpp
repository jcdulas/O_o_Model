// The stored columns of the cards of the family "tables", for the query engine (ColumnExport.hpp).
// One block a card type: its type index, then a getter a column.

#include "oor/base/text/TextUtilities.hpp"
#include "oor/model/cards/tables/tableDynamic/TableDynamicTable.hpp"
#include "oor/model/cards/tables/tableDynamicPolynomial/TableDynamicPolynomialTable.hpp"
#include "oor/model/cards/tables/tableDynamicScaled/TableDynamicScaledTable.hpp"
#include "oor/model/cards/tables/tableDynamicShifted/TableDynamicShiftedTable.hpp"
#include "oor/model/cards/tables/tableDynamicTwoVariables/TableDynamicTwoVariablesTable.hpp"
#include "oor/model/cards/tables/tableFatigueHistory/TableFatigueHistoryTable.hpp"
#include "oor/model/cards/tables/tableGustSpectrum/TableGustSpectrumTable.hpp"
#include "oor/model/cards/tables/tableHeat/TableHeatTable.hpp"
#include "oor/model/cards/tables/tableHeatTwoVariables/TableHeatTwoVariablesTable.hpp"
#include "oor/model/cards/tables/tableMaterial/TableMaterialTable.hpp"
#include "oor/model/cards/tables/tableMaterialPolynomial/TableMaterialPolynomialTable.hpp"
#include "oor/model/cards/tables/tableMaterialScaled/TableMaterialScaledTable.hpp"
#include "oor/model/cards/tables/tableMaterialShifted/TableMaterialShiftedTable.hpp"
#include "oor/model/cards/tables/tableModalDamping/TableModalDampingTable.hpp"
#include "oor/model/cards/tables/tableMultiVariableByPoint/TableMultiVariableByPointTable.hpp"
#include "oor/model/cards/tables/tableMultiVariableOrdered/TableMultiVariableOrderedTable.hpp"
#include "oor/model/cards/tables/tableOneVariable/TableOneVariableTable.hpp"
#include "oor/model/cards/tables/tableRandomSpectrum/TableRandomSpectrumTable.hpp"
#include "oor/model/cards/tables/tableScattered3D/TableScattered3DTable.hpp"
#include "oor/model/cards/tables/tableStress/TableStressTable.hpp"
#include "oor/model/cards/tables/tableStressTemperature/TableStressTemperatureTable.hpp"
#include "oor/model/cards/tables/tableTimeHistoryFile/TableTimeHistoryFileTable.hpp"
#include "oor/model/cards/tables/tableUserRoutine/TableUserRoutineTable.hpp"
#include "oor/query/providers/ColumnExport.hpp"

namespace oor::query::column_export
{

void registerTablesColumns(StoredColumnCatalogue& catalogue)
{
    {
        using model::TableModalDampingTable;
        const std::uint16_t type = model::typeIndexOf<TableModalDampingTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableModalDampingTable>().idColumn()); });
        registerColumn(catalogue, type, "kind", [](const auto& model)
                       { return exportColumn(model->template table<TableModalDampingTable>().typeColumn()); });
        registerColumn(catalogue, type, "x", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableModalDampingTable>().xColumn()); });
        registerColumn(catalogue, type, "y", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableModalDampingTable>().yColumn()); });
    }
    {
        using model::TableOneVariableTable;
        const std::uint16_t type = model::typeIndexOf<TableOneVariableTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableOneVariableTable>().idColumn()); });
    }
    {
        using model::TableMultiVariableOrderedTable;
        const std::uint16_t type = model::typeIndexOf<TableMultiVariableOrderedTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableMultiVariableOrderedTable>().idColumn()); });
    }
    {
        using model::TableMultiVariableByPointTable;
        const std::uint16_t type = model::typeIndexOf<TableMultiVariableByPointTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableMultiVariableByPointTable>().idColumn()); });
    }
    {
        using model::TableScattered3DTable;
        const std::uint16_t type = model::typeIndexOf<TableScattered3DTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableScattered3DTable>().idColumn()); });
    }
    {
        using model::TableDynamicTable;
        const std::uint16_t type = model::typeIndexOf<TableDynamicTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableDynamicTable>().idColumn()); });
        registerColumn(catalogue, type, "xAxisKind", [](const auto& model)
                       { return exportColumn(model->template table<TableDynamicTable>().xAxisKindColumn()); });
        registerColumn(catalogue, type, "yAxisKind", [](const auto& model)
                       { return exportColumn(model->template table<TableDynamicTable>().yAxisKindColumn()); });
        registerColumn(catalogue, type, "x", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableDynamicTable>().xColumn()); });
        registerColumn(catalogue, type, "y", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableDynamicTable>().yColumn()); });
    }
    {
        using model::TableDynamicShiftedTable;
        const std::uint16_t type = model::typeIndexOf<TableDynamicShiftedTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableDynamicShiftedTable>().idColumn()); });
        registerColumn(
            catalogue, type, "abscissaShift", [](const auto& model)
            { return exportColumn(model->template table<TableDynamicShiftedTable>().abscissaShiftColumn()); });
        registerColumn(catalogue, type, "x", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableDynamicShiftedTable>().xColumn()); });
        registerColumn(catalogue, type, "y", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableDynamicShiftedTable>().yColumn()); });
    }
    {
        using model::TableDynamicScaledTable;
        const std::uint16_t type = model::typeIndexOf<TableDynamicScaledTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableDynamicScaledTable>().idColumn()); });
        registerColumn(
            catalogue, type, "abscissaShift", [](const auto& model)
            { return exportColumn(model->template table<TableDynamicScaledTable>().abscissaShiftColumn()); });
        registerColumn(
            catalogue, type, "abscissaScale", [](const auto& model)
            { return exportColumn(model->template table<TableDynamicScaledTable>().abscissaScaleColumn()); });
        registerColumn(catalogue, type, "x", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableDynamicScaledTable>().xColumn()); });
        registerColumn(catalogue, type, "y", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableDynamicScaledTable>().yColumn()); });
    }
    {
        using model::TableDynamicPolynomialTable;
        const std::uint16_t type = model::typeIndexOf<TableDynamicPolynomialTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableDynamicPolynomialTable>().idColumn()); });
        registerColumn(
            catalogue, type, "abscissaShift", [](const auto& model)
            { return exportColumn(model->template table<TableDynamicPolynomialTable>().abscissaShiftColumn()); });
        registerColumn(
            catalogue, type, "abscissaScale", [](const auto& model)
            { return exportColumn(model->template table<TableDynamicPolynomialTable>().abscissaScaleColumn()); });
        registerColumn(
            catalogue, type, "abscissaMinimum", [](const auto& model)
            { return exportColumn(model->template table<TableDynamicPolynomialTable>().abscissaMinimumColumn()); });
        registerColumn(
            catalogue, type, "abscissaMaximum", [](const auto& model)
            { return exportColumn(model->template table<TableDynamicPolynomialTable>().abscissaMaximumColumn()); });
        registerColumn(
            catalogue, type, "coefficients", [](const auto& model)
            { return exportVariableColumn(model->template table<TableDynamicPolynomialTable>().coefficientColumn()); });
    }
    {
        using model::TableDynamicTwoVariablesTable;
        const std::uint16_t type = model::typeIndexOf<TableDynamicTwoVariablesTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableDynamicTwoVariablesTable>().idColumn()); });
        registerColumn(
            catalogue, type, "x", [](const auto& model)
            { return exportVariableColumn(model->template table<TableDynamicTwoVariablesTable>().xColumn()); });
        registerColumn(
            catalogue, type, "tables", [](const auto& model)
            { return exportVariableColumn(model->template table<TableDynamicTwoVariablesTable>().tablesColumn()); });
    }
    {
        using model::TableHeatTable;
        const std::uint16_t type = model::typeIndexOf<TableHeatTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableHeatTable>().idColumn()); });
        registerColumn(catalogue, type, "x", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableHeatTable>().xColumn()); });
        registerColumn(catalogue, type, "y", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableHeatTable>().yColumn()); });
    }
    {
        using model::TableHeatTwoVariablesTable;
        const std::uint16_t type = model::typeIndexOf<TableHeatTwoVariablesTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableHeatTwoVariablesTable>().idColumn()); });
        registerColumn(catalogue, type, "x", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableHeatTwoVariablesTable>().xColumn()); });
        registerColumn(
            catalogue, type, "tables", [](const auto& model)
            { return exportVariableColumn(model->template table<TableHeatTwoVariablesTable>().tablesColumn()); });
    }
    {
        using model::TableMaterialTable;
        const std::uint16_t type = model::typeIndexOf<TableMaterialTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableMaterialTable>().idColumn()); });
        registerColumn(catalogue, type, "xAxisKind", [](const auto& model)
                       { return exportColumn(model->template table<TableMaterialTable>().xAxisKindColumn()); });
        registerColumn(catalogue, type, "yAxisKind", [](const auto& model)
                       { return exportColumn(model->template table<TableMaterialTable>().yAxisKindColumn()); });
        registerColumn(catalogue, type, "x", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableMaterialTable>().xColumn()); });
        registerColumn(catalogue, type, "y", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableMaterialTable>().yColumn()); });
    }
    {
        using model::TableMaterialShiftedTable;
        const std::uint16_t type = model::typeIndexOf<TableMaterialShiftedTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableMaterialShiftedTable>().idColumn()); });
        registerColumn(
            catalogue, type, "abscissaShift", [](const auto& model)
            { return exportColumn(model->template table<TableMaterialShiftedTable>().abscissaShiftColumn()); });
        registerColumn(catalogue, type, "x", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableMaterialShiftedTable>().xColumn()); });
        registerColumn(catalogue, type, "y", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableMaterialShiftedTable>().yColumn()); });
    }
    {
        using model::TableMaterialScaledTable;
        const std::uint16_t type = model::typeIndexOf<TableMaterialScaledTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableMaterialScaledTable>().idColumn()); });
        registerColumn(
            catalogue, type, "abscissaShift", [](const auto& model)
            { return exportColumn(model->template table<TableMaterialScaledTable>().abscissaShiftColumn()); });
        registerColumn(
            catalogue, type, "abscissaScale", [](const auto& model)
            { return exportColumn(model->template table<TableMaterialScaledTable>().abscissaScaleColumn()); });
        registerColumn(catalogue, type, "x", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableMaterialScaledTable>().xColumn()); });
        registerColumn(catalogue, type, "y", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableMaterialScaledTable>().yColumn()); });
    }
    {
        using model::TableMaterialPolynomialTable;
        const std::uint16_t type = model::typeIndexOf<TableMaterialPolynomialTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableMaterialPolynomialTable>().idColumn()); });
        registerColumn(
            catalogue, type, "abscissaShift", [](const auto& model)
            { return exportColumn(model->template table<TableMaterialPolynomialTable>().abscissaShiftColumn()); });
        registerColumn(
            catalogue, type, "abscissaScale", [](const auto& model)
            { return exportColumn(model->template table<TableMaterialPolynomialTable>().abscissaScaleColumn()); });
        registerColumn(
            catalogue, type, "abscissaMinimum", [](const auto& model)
            { return exportColumn(model->template table<TableMaterialPolynomialTable>().abscissaMinimumColumn()); });
        registerColumn(
            catalogue, type, "abscissaMaximum", [](const auto& model)
            { return exportColumn(model->template table<TableMaterialPolynomialTable>().abscissaMaximumColumn()); });
        registerColumn(
            catalogue, type, "coefficients",
            [](const auto& model)
            {
                return exportVariableColumn(model->template table<TableMaterialPolynomialTable>().coefficientColumn());
            });
    }
    {
        using model::TableStressTable;
        const std::uint16_t type = model::typeIndexOf<TableStressTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableStressTable>().idColumn()); });
        registerColumn(catalogue, type, "kind", [](const auto& model)
                       { return exportColumn(model->template table<TableStressTable>().kindColumn()); });
        registerColumn(catalogue, type, "x", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableStressTable>().xColumn()); });
        registerColumn(catalogue, type, "y", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableStressTable>().yColumn()); });
    }
    {
        using model::TableStressTemperatureTable;
        const std::uint16_t type = model::typeIndexOf<TableStressTemperatureTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableStressTemperatureTable>().idColumn()); });
        registerColumn(
            catalogue, type, "temperatures",
            [](const auto& model)
            {
                return exportVariableColumn(model->template table<TableStressTemperatureTable>().temperaturesColumn());
            });
        registerColumn(
            catalogue, type, "tables", [](const auto& model)
            { return exportVariableColumn(model->template table<TableStressTemperatureTable>().tablesColumn()); });
    }
    {
        using model::TableFatigueHistoryTable;
        const std::uint16_t type = model::typeIndexOf<TableFatigueHistoryTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableFatigueHistoryTable>().idColumn()); });
        registerColumn(
            catalogue, type, "ordinate", [](const auto& model)
            { return exportVariableColumn(model->template table<TableFatigueHistoryTable>().ordinateColumn()); });
    }
    {
        using model::TableTimeHistoryFileTable;
        const std::uint16_t type = model::typeIndexOf<TableTimeHistoryFileTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableTimeHistoryFileTable>().idColumn()); });
    }
    {
        using model::TableUserRoutineTable;
        const std::uint16_t type = model::typeIndexOf<TableUserRoutineTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableUserRoutineTable>().idColumn()); });
    }
    {
        using model::TableRandomSpectrumTable;
        const std::uint16_t type = model::typeIndexOf<TableRandomSpectrumTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableRandomSpectrumTable>().idColumn()); });
        registerColumn(catalogue, type, "xAxisKind", [](const auto& model)
                       { return exportColumn(model->template table<TableRandomSpectrumTable>().xAxisKindColumn()); });
        registerColumn(catalogue, type, "yAxisKind", [](const auto& model)
                       { return exportColumn(model->template table<TableRandomSpectrumTable>().yAxisKindColumn()); });
        registerColumn(catalogue, type, "x", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableRandomSpectrumTable>().xColumn()); });
        registerColumn(catalogue, type, "y", [](const auto& model)
                       { return exportVariableColumn(model->template table<TableRandomSpectrumTable>().yColumn()); });
    }
    {
        using model::TableGustSpectrumTable;
        const std::uint16_t type = model::typeIndexOf<TableGustSpectrumTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TableGustSpectrumTable>().idColumn()); });
        registerColumn(catalogue, type, "kind", [](const auto& model)
                       { return exportColumn(model->template table<TableGustSpectrumTable>().kindColumn()); });
        registerColumn(
            catalogue, type, "turbulenceScaleRatio", [](const auto& model)
            { return exportColumn(model->template table<TableGustSpectrumTable>().turbulenceScaleRatioColumn()); });
        registerColumn(catalogue, type, "gustVelocity", [](const auto& model)
                       { return exportColumn(model->template table<TableGustSpectrumTable>().gustVelocityColumn()); });
    }
}

} // namespace oor::query::column_export
