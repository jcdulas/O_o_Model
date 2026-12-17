// The stored columns of the cards of the family "sets", for the query engine (ColumnExport.hpp).
// One block a card type: its type index, then a getter a column.

#include "oor/base/text/DigitSets.hpp"
#include "oor/base/text/TextUtilities.hpp"
#include "oor/model/cards/sets/aeroPrismNodeSet/AeroPrismNodeSetTable.hpp"
#include "oor/model/cards/sets/analysisDofSet/AnalysisDofSetTable.hpp"
#include "oor/model/cards/sets/analysisDofSetList/AnalysisDofSetListTable.hpp"
#include "oor/model/cards/sets/axisymOmittedDofSet/AxisymOmittedDofSetTable.hpp"
#include "oor/model/cards/sets/dofSetRenames/DofSetRenamesTable.hpp"
#include "oor/model/cards/sets/fixedBoundaryDofSet/FixedBoundaryDofSetTable.hpp"
#include "oor/model/cards/sets/fixedBoundaryDofSetList/FixedBoundaryDofSetListTable.hpp"
#include "oor/model/cards/sets/freeBoundaryDofSet/FreeBoundaryDofSetTable.hpp"
#include "oor/model/cards/sets/freeBoundaryDofSetList/FreeBoundaryDofSetListTable.hpp"
#include "oor/model/cards/sets/generalizedDofSet/GeneralizedDofSetTable.hpp"
#include "oor/model/cards/sets/generalizedDofSetList/GeneralizedDofSetListTable.hpp"
#include "oor/model/cards/sets/idList/IdListTable.hpp"
#include "oor/model/cards/sets/omittedDofSet/OmittedDofSetTable.hpp"
#include "oor/model/cards/sets/omittedDofSetList/OmittedDofSetListTable.hpp"
#include "oor/model/cards/sets/propertyIdList/PropertyIdListTable.hpp"
#include "oor/model/cards/sets/radiatedPowerPanelSet/RadiatedPowerPanelSetTable.hpp"
#include "oor/model/cards/sets/shapeBoundaryNodeSet/ShapeBoundaryNodeSetTable.hpp"
#include "oor/model/cards/sets/typedIdList/TypedIdListTable.hpp"
#include "oor/model/cards/sets/userDofSet/UserDofSetTable.hpp"
#include "oor/model/cards/sets/userDofSetList/UserDofSetListTable.hpp"
#include "oor/query/providers/ColumnExport.hpp"

namespace oor::query::column_export
{

void registerSetsColumns(StoredColumnCatalogue& catalogue)
{
    {
        using model::AnalysisDofSetTable;
        const std::uint16_t type = model::typeIndexOf<AnalysisDofSetTable>();
        registerColumn(catalogue, type, "node", [](const auto& model)
                       { return exportVariableColumn(model->template table<AnalysisDofSetTable>().nodeColumn()); });
        registerColumn(
            catalogue, type, "component", [](const auto& model)
            { return exportVariableColumn(model->template table<AnalysisDofSetTable>().componentColumn()); });
    }
    {
        using model::AnalysisDofSetListTable;
        const std::uint16_t type = model::typeIndexOf<AnalysisDofSetListTable>();
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<AnalysisDofSetListTable>().componentsColumn()); });
        registerColumn(catalogue, type, "runs", [](const auto& model)
                       { return exportVariableColumn(model->template table<AnalysisDofSetListTable>().runsColumn()); });
    }
    {
        using model::ShapeBoundaryNodeSetTable;
        const std::uint16_t type = model::typeIndexOf<ShapeBoundaryNodeSetTable>();
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<ShapeBoundaryNodeSetTable>().componentsColumn()); });
        registerColumn(
            catalogue, type, "runs", [](const auto& model)
            { return exportVariableColumn(model->template table<ShapeBoundaryNodeSetTable>().runsColumn()); });
    }
    {
        using model::FixedBoundaryDofSetTable;
        const std::uint16_t type = model::typeIndexOf<FixedBoundaryDofSetTable>();
        registerColumn(
            catalogue, type, "node", [](const auto& model)
            { return exportVariableColumn(model->template table<FixedBoundaryDofSetTable>().nodeColumn()); });
        registerColumn(
            catalogue, type, "component", [](const auto& model)
            { return exportVariableColumn(model->template table<FixedBoundaryDofSetTable>().componentColumn()); });
    }
    {
        using model::FixedBoundaryDofSetListTable;
        const std::uint16_t type = model::typeIndexOf<FixedBoundaryDofSetListTable>();
        registerColumn(
            catalogue, type, "components", [](const auto& model)
            { return exportColumn(model->template table<FixedBoundaryDofSetListTable>().componentsColumn()); });
        registerColumn(
            catalogue, type, "runs", [](const auto& model)
            { return exportVariableColumn(model->template table<FixedBoundaryDofSetListTable>().runsColumn()); });
    }
    {
        using model::FreeBoundaryDofSetTable;
        const std::uint16_t type = model::typeIndexOf<FreeBoundaryDofSetTable>();
        registerColumn(catalogue, type, "node", [](const auto& model)
                       { return exportVariableColumn(model->template table<FreeBoundaryDofSetTable>().nodeColumn()); });
        registerColumn(
            catalogue, type, "component", [](const auto& model)
            { return exportVariableColumn(model->template table<FreeBoundaryDofSetTable>().componentColumn()); });
    }
    {
        using model::FreeBoundaryDofSetListTable;
        const std::uint16_t type = model::typeIndexOf<FreeBoundaryDofSetListTable>();
        registerColumn(
            catalogue, type, "components", [](const auto& model)
            { return exportColumn(model->template table<FreeBoundaryDofSetListTable>().componentsColumn()); });
        registerColumn(
            catalogue, type, "runs", [](const auto& model)
            { return exportVariableColumn(model->template table<FreeBoundaryDofSetListTable>().runsColumn()); });
    }
    {
        using model::DofSetRenamesTable;
        const std::uint16_t type = model::typeIndexOf<DofSetRenamesTable>();
        registerColumn(catalogue, type, "renameCount", [](const auto& model)
                       { return exportColumn(model->template table<DofSetRenamesTable>().renameCountColumn()); });
    }
    {
        using model::RadiatedPowerPanelSetTable;
        const std::uint16_t type = model::typeIndexOf<RadiatedPowerPanelSetTable>();
        registerColumn(
            catalogue, type, "panelCount", [](const auto& model)
            { return exportColumn(model->template table<RadiatedPowerPanelSetTable>().panelCountColumn()); });
    }
    {
        using model::OmittedDofSetTable;
        const std::uint16_t type = model::typeIndexOf<OmittedDofSetTable>();
        registerColumn(catalogue, type, "node", [](const auto& model)
                       { return exportVariableColumn(model->template table<OmittedDofSetTable>().nodeColumn()); });
        registerColumn(catalogue, type, "component", [](const auto& model)
                       { return exportVariableColumn(model->template table<OmittedDofSetTable>().componentColumn()); });
    }
    {
        using model::OmittedDofSetListTable;
        const std::uint16_t type = model::typeIndexOf<OmittedDofSetListTable>();
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<OmittedDofSetListTable>().componentsColumn()); });
        registerColumn(catalogue, type, "runs", [](const auto& model)
                       { return exportVariableColumn(model->template table<OmittedDofSetListTable>().runsColumn()); });
    }
    {
        using model::AxisymOmittedDofSetTable;
        const std::uint16_t type = model::typeIndexOf<AxisymOmittedDofSetTable>();
        registerColumn(catalogue, type, "count", [](const auto& model)
                       { return exportColumn(model->template table<AxisymOmittedDofSetTable>().countColumn()); });
    }
    {
        using model::GeneralizedDofSetTable;
        const std::uint16_t type = model::typeIndexOf<GeneralizedDofSetTable>();
        registerColumn(catalogue, type, "node", [](const auto& model)
                       { return exportVariableColumn(model->template table<GeneralizedDofSetTable>().nodeColumn()); });
        registerColumn(
            catalogue, type, "component", [](const auto& model)
            { return exportVariableColumn(model->template table<GeneralizedDofSetTable>().componentColumn()); });
    }
    {
        using model::GeneralizedDofSetListTable;
        const std::uint16_t type = model::typeIndexOf<GeneralizedDofSetListTable>();
        registerColumn(
            catalogue, type, "components", [](const auto& model)
            { return exportColumn(model->template table<GeneralizedDofSetListTable>().componentsColumn()); });
        registerColumn(
            catalogue, type, "runs", [](const auto& model)
            { return exportVariableColumn(model->template table<GeneralizedDofSetListTable>().runsColumn()); });
    }
    {
        using model::IdListTable;
        const std::uint16_t type = model::typeIndexOf<IdListTable>();
        registerColumn(catalogue, type, "id",
                       [](const auto& model) { return exportColumn(model->template table<IdListTable>().idColumn()); });
        registerColumn(catalogue, type, "skin", [](const auto& model)
                       { return exportColumn(model->template table<IdListTable>().skinColumn()); });
        registerColumn(catalogue, type, "runs", [](const auto& model)
                       { return exportVariableColumn(model->template table<IdListTable>().runsColumn()); });
    }
    {
        using model::AeroPrismNodeSetTable;
        const std::uint16_t type = model::typeIndexOf<AeroPrismNodeSetTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AeroPrismNodeSetTable>().idColumn()); });
        registerColumn(catalogue, type, "aeroPanelId", [](const auto& model)
                       { return exportColumn(model->template table<AeroPrismNodeSetTable>().aeroPanelIdColumn()); });
        registerColumn(catalogue, type, "spanStart", [](const auto& model)
                       { return exportColumn(model->template table<AeroPrismNodeSetTable>().spanStartColumn()); });
        registerColumn(catalogue, type, "spanEnd", [](const auto& model)
                       { return exportColumn(model->template table<AeroPrismNodeSetTable>().spanEndColumn()); });
        registerColumn(catalogue, type, "chordStart", [](const auto& model)
                       { return exportColumn(model->template table<AeroPrismNodeSetTable>().chordStartColumn()); });
        registerColumn(catalogue, type, "chordEnd", [](const auto& model)
                       { return exportColumn(model->template table<AeroPrismNodeSetTable>().chordEndColumn()); });
        registerColumn(catalogue, type, "zMaximum", [](const auto& model)
                       { return exportColumn(model->template table<AeroPrismNodeSetTable>().zMaximumColumn()); });
        registerColumn(catalogue, type, "zMinimum", [](const auto& model)
                       { return exportColumn(model->template table<AeroPrismNodeSetTable>().zMinimumColumn()); });
    }
    {
        using model::TypedIdListTable;
        const std::uint16_t type = model::typeIndexOf<TypedIdListTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<TypedIdListTable>().idColumn()); });
        registerColumn(catalogue, type, "kind", [](const auto& model)
                       { return exportColumn(model->template table<TypedIdListTable>().kindColumn()); });
        registerColumn(catalogue, type, "runs", [](const auto& model)
                       { return exportVariableColumn(model->template table<TypedIdListTable>().runsColumn()); });
    }
    {
        using model::PropertyIdListTable;
        const std::uint16_t type = model::typeIndexOf<PropertyIdListTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<PropertyIdListTable>().idColumn()); });
    }
    {
        using model::UserDofSetTable;
        const std::uint16_t type = model::typeIndexOf<UserDofSetTable>();
        registerColumn(catalogue, type, "setName", [](const auto& model)
                       { return exportTextColumn(model->template table<UserDofSetTable>().setNameColumn()); });
        registerColumn(catalogue, type, "node", [](const auto& model)
                       { return exportVariableColumn(model->template table<UserDofSetTable>().nodeColumn()); });
        registerColumn(catalogue, type, "component", [](const auto& model)
                       { return exportVariableColumn(model->template table<UserDofSetTable>().componentColumn()); });
    }
    {
        using model::UserDofSetListTable;
        const std::uint16_t type = model::typeIndexOf<UserDofSetListTable>();
        registerColumn(catalogue, type, "setName", [](const auto& model)
                       { return exportTextColumn(model->template table<UserDofSetListTable>().setNameColumn()); });
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<UserDofSetListTable>().componentsColumn()); });
        registerColumn(catalogue, type, "runs", [](const auto& model)
                       { return exportVariableColumn(model->template table<UserDofSetListTable>().runsColumn()); });
    }
}

} // namespace oor::query::column_export
