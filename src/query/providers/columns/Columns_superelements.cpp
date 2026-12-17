// The stored columns of the cards of the family "superelements", for the query engine (ColumnExport.hpp).
// One block a card type: its type index, then a getter a column.

#include "oor/base/text/DigitSets.hpp"
#include "oor/base/text/TextUtilities.hpp"
#include "oor/model/cards/superelements/axisymConeSector/AxisymConeSectorTable.hpp"
#include "oor/model/cards/superelements/axisymConeSupport/AxisymConeSupportTable.hpp"
#include "oor/model/cards/superelements/massCaseCombination/MassCaseCombinationTable.hpp"
#include "oor/model/cards/superelements/reductionFixedDofList/ReductionFixedDofListTable.hpp"
#include "oor/model/cards/superelements/reductionFixedDofs/ReductionFixedDofsTable.hpp"
#include "oor/model/cards/superelements/reductionFreeDofList/ReductionFreeDofListTable.hpp"
#include "oor/model/cards/superelements/reductionFreeDofs/ReductionFreeDofsTable.hpp"
#include "oor/model/cards/superelements/superelementAccessPoints/SuperelementAccessPointsTable.hpp"
#include "oor/model/cards/superelements/superelementBoundarySearch/SuperelementBoundarySearchTable.hpp"
#include "oor/model/cards/superelements/superelementBulkOptions/SuperelementBulkOptionsTable.hpp"
#include "oor/model/cards/superelements/superelementConnection/SuperelementConnectionTable.hpp"
#include "oor/model/cards/superelements/superelementCopyPoints/SuperelementCopyPointsTable.hpp"
#include "oor/model/cards/superelements/superelementCopySequence/SuperelementCopySequenceTable.hpp"
#include "oor/model/cards/superelements/superelementDesignLink/SuperelementDesignLinkTable.hpp"
#include "oor/model/cards/superelements/superelementDesignRespCombined/SuperelementDesignRespCombinedTable.hpp"
#include "oor/model/cards/superelements/superelementDesignRespUserRoutine/SuperelementDesignRespUserRoutineTable.hpp"
#include "oor/model/cards/superelements/superelementElemTransfer/SuperelementElemTransferTable.hpp"
#include "oor/model/cards/superelements/superelementExcludedNodes/SuperelementExcludedNodesTable.hpp"
#include "oor/model/cards/superelements/superelementExteriorPoints/SuperelementExteriorPointsTable.hpp"
#include "oor/model/cards/superelements/superelementExternalBoundary/SuperelementExternalBoundaryTable.hpp"
#include "oor/model/cards/superelements/superelementFixedDofSet/SuperelementFixedDofSetTable.hpp"
#include "oor/model/cards/superelements/superelementFixedDofSetList/SuperelementFixedDofSetListTable.hpp"
#include "oor/model/cards/superelements/superelementFreeDofSet/SuperelementFreeDofSetTable.hpp"
#include "oor/model/cards/superelements/superelementFreeDofSetList/SuperelementFreeDofSetListTable.hpp"
#include "oor/model/cards/superelements/superelementGeneralizedDofSet/SuperelementGeneralizedDofSetTable.hpp"
#include "oor/model/cards/superelements/superelementGeneralizedDofSetList/SuperelementGeneralizedDofSetListTable.hpp"
#include "oor/model/cards/superelements/superelementGeneralizedPointCount/SuperelementGeneralizedPointCountTable.hpp"
#include "oor/model/cards/superelements/superelementInteriorNodes/SuperelementInteriorNodesTable.hpp"
#include "oor/model/cards/superelements/superelementLabel/SuperelementLabelTable.hpp"
#include "oor/model/cards/superelements/superelementLoadScale/SuperelementLoadScaleTable.hpp"
#include "oor/model/cards/superelements/superelementLocation/SuperelementLocationTable.hpp"
#include "oor/model/cards/superelements/superelementMirrorPlane/SuperelementMirrorPlaneTable.hpp"
#include "oor/model/cards/superelements/superelementReleasedDofs/SuperelementReleasedDofsTable.hpp"
#include "oor/model/cards/superelements/superelementSupport/SuperelementSupportTable.hpp"
#include "oor/model/cards/superelements/superelementTree/SuperelementTreeTable.hpp"
#include "oor/model/cards/superelements/superelementUserDofSet/SuperelementUserDofSetTable.hpp"
#include "oor/model/cards/superelements/superelementUserDofSetList/SuperelementUserDofSetListTable.hpp"
#include "oor/query/providers/ColumnExport.hpp"

namespace oor::query::column_export
{

void registerSuperelementsColumns(StoredColumnCatalogue& catalogue)
{
    {
        using model::SuperelementAccessPointsTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementAccessPointsTable>();
        registerColumn(
            catalogue, type, "nodeIds", [](const auto& model)
            { return exportVariableColumn(model->template table<SuperelementAccessPointsTable>().nodeIdsColumn()); });
    }
    {
        using model::ReductionFixedDofsTable;
        const std::uint16_t type = model::typeIndexOf<ReductionFixedDofsTable>();
        registerColumn(catalogue, type, "node", [](const auto& model)
                       { return exportVariableColumn(model->template table<ReductionFixedDofsTable>().nodeColumn()); });
        registerColumn(
            catalogue, type, "component", [](const auto& model)
            { return exportVariableColumn(model->template table<ReductionFixedDofsTable>().componentColumn()); });
    }
    {
        using model::ReductionFixedDofListTable;
        const std::uint16_t type = model::typeIndexOf<ReductionFixedDofListTable>();
        registerColumn(
            catalogue, type, "components", [](const auto& model)
            { return exportColumn(model->template table<ReductionFixedDofListTable>().componentsColumn()); });
        registerColumn(
            catalogue, type, "runs", [](const auto& model)
            { return exportVariableColumn(model->template table<ReductionFixedDofListTable>().runsColumn()); });
    }
    {
        using model::ReductionFreeDofListTable;
        const std::uint16_t type = model::typeIndexOf<ReductionFreeDofListTable>();
        registerColumn(catalogue, type, "components", [](const auto& model)
                       { return exportColumn(model->template table<ReductionFreeDofListTable>().componentsColumn()); });
        registerColumn(
            catalogue, type, "runs", [](const auto& model)
            { return exportVariableColumn(model->template table<ReductionFreeDofListTable>().runsColumn()); });
        registerColumn(catalogue, type, "all", [](const auto& model)
                       { return exportColumn(model->template table<ReductionFreeDofListTable>().allColumn()); });
    }
    {
        using model::ReductionFreeDofsTable;
        const std::uint16_t type = model::typeIndexOf<ReductionFreeDofsTable>();
        registerColumn(catalogue, type, "node", [](const auto& model)
                       { return exportVariableColumn(model->template table<ReductionFreeDofsTable>().nodeColumn()); });
        registerColumn(
            catalogue, type, "component", [](const auto& model)
            { return exportVariableColumn(model->template table<ReductionFreeDofsTable>().componentColumn()); });
    }
    {
        using model::SuperelementCopyPointsTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementCopyPointsTable>();
        registerColumn(catalogue, type, "number", [](const auto& model)
                       { return exportColumn(model->template table<SuperelementCopyPointsTable>().numberColumn()); });
    }
    {
        using model::SuperelementExteriorPointsTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementExteriorPointsTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementExteriorPointsTable>().superelementIdColumn()); });
    }
    {
        using model::SuperelementExternalBoundaryTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementExternalBoundaryTable>();
        registerColumn(
            catalogue, type, "count", [](const auto& model)
            { return exportColumn(model->template table<SuperelementExternalBoundaryTable>().countColumn()); });
    }
    {
        using model::MassCaseCombinationTable;
        const std::uint16_t type = model::typeIndexOf<MassCaseCombinationTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<MassCaseCombinationTable>().idColumn()); });
        registerColumn(
            catalogue, type, "overallScale", [](const auto& model)
            { return exportColumn(model->template table<MassCaseCombinationTable>().overallScaleColumn()); });
    }
    {
        using model::SuperelementReleasedDofsTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementReleasedDofsTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementReleasedDofsTable>().superelementIdColumn()); });
    }
    {
        using model::SuperelementBoundarySearchTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementBoundarySearchTable>();
        registerColumn(
            catalogue, type, "superelementIdA", [](const auto& model)
            { return exportColumn(model->template table<SuperelementBoundarySearchTable>().superelementIdAColumn()); });
    }
    {
        using model::SuperelementFixedDofSetTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementFixedDofSetTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementFixedDofSetTable>().superelementIdColumn()); });
    }
    {
        using model::SuperelementFixedDofSetListTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementFixedDofSetListTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementFixedDofSetListTable>().superelementIdColumn()); });
    }
    {
        using model::SuperelementBulkOptionsTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementBulkOptionsTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementBulkOptionsTable>().superelementIdColumn()); });
        registerColumn(
            catalogue, type, "partType", [](const auto& model)
            { return exportColumn(model->template table<SuperelementBulkOptionsTable>().partTypeColumn()); });
        registerColumn(catalogue, type, "referenceSuperelementId",
                       [](const auto& model)
                       {
                           return exportColumn(
                               model->template table<SuperelementBulkOptionsTable>().referenceSuperelementIdColumn());
                       });
        registerColumn(catalogue, type, "method", [](const auto& model)
                       { return exportColumn(model->template table<SuperelementBulkOptionsTable>().methodColumn()); });
        registerColumn(
            catalogue, type, "tolerance", [](const auto& model)
            { return exportColumn(model->template table<SuperelementBulkOptionsTable>().toleranceColumn()); });
        registerColumn(
            catalogue, type, "location", [](const auto& model)
            { return exportColumn(model->template table<SuperelementBulkOptionsTable>().locationColumn()); });
        registerColumn(
            catalogue, type, "unitNumber", [](const auto& model)
            { return exportColumn(model->template table<SuperelementBulkOptionsTable>().unitNumberColumn()); });
    }
    {
        using model::SuperelementConnectionTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementConnectionTable>();
        registerColumn(
            catalogue, type, "superelementIdA", [](const auto& model)
            { return exportColumn(model->template table<SuperelementConnectionTable>().superelementIdAColumn()); });
        registerColumn(
            catalogue, type, "superelementIdB", [](const auto& model)
            { return exportColumn(model->template table<SuperelementConnectionTable>().superelementIdBColumn()); });
    }
    {
        using model::SuperelementFreeDofSetTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementFreeDofSetTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementFreeDofSetTable>().superelementIdColumn()); });
    }
    {
        using model::SuperelementFreeDofSetListTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementFreeDofSetListTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementFreeDofSetListTable>().superelementIdColumn()); });
    }
    {
        using model::AxisymConeSectorTable;
        const std::uint16_t type = model::typeIndexOf<AxisymConeSectorTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<AxisymConeSectorTable>().idColumn()); });
        registerColumn(catalogue, type, "ringId", [](const auto& model)
                       { return exportColumn(model->template table<AxisymConeSectorTable>().ringIdColumn()); });
        registerColumn(catalogue, type, "radius", [](const auto& model)
                       { return exportColumn(model->template table<AxisymConeSectorTable>().radiusColumn()); });
        registerColumn(catalogue, type, "phiAngle1", [](const auto& model)
                       { return exportColumn(model->template table<AxisymConeSectorTable>().phiAngle1Column()); });
        registerColumn(catalogue, type, "phiAngle2", [](const auto& model)
                       { return exportColumn(model->template table<AxisymConeSectorTable>().phiAngle2Column()); });
    }
    {
        using model::SuperelementDesignLinkTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementDesignLinkTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<SuperelementDesignLinkTable>().idColumn()); });
    }
    {
        using model::SuperelementDesignRespCombinedTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementDesignRespCombinedTable>();
        registerColumn(
            catalogue, type, "id", [](const auto& model)
            { return exportColumn(model->template table<SuperelementDesignRespCombinedTable>().idColumn()); });
    }
    {
        using model::SuperelementDesignRespUserRoutineTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementDesignRespUserRoutineTable>();
        registerColumn(
            catalogue, type, "id", [](const auto& model)
            { return exportColumn(model->template table<SuperelementDesignRespUserRoutineTable>().idColumn()); });
    }
    {
        using model::SuperelementElemTransferTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementElemTransferTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementElemTransferTable>().superelementIdColumn()); });
    }
    {
        using model::SuperelementExcludedNodesTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementExcludedNodesTable>();
        registerColumn(
            catalogue, type, "superelementIdA", [](const auto& model)
            { return exportColumn(model->template table<SuperelementExcludedNodesTable>().superelementIdAColumn()); });
    }
    {
        using model::SuperelementLabelTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementLabelTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementLabelTable>().superelementIdColumn()); });
        registerColumn(
            catalogue, type, "entryLabel", [](const auto& model)
            { return exportTextColumn(model->template table<SuperelementLabelTable>().entryLabelColumn()); });
    }
    {
        using model::SuperelementLoadScaleTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementLoadScaleTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<SuperelementLoadScaleTable>().idColumn()); });
    }
    {
        using model::SuperelementLocationTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementLocationTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementLocationTable>().superelementIdColumn()); });
        registerColumn(catalogue, type, "pointsA", [](const auto& model)
                       { return exportColumn(model->template table<SuperelementLocationTable>().pointsAColumn()); });
        registerColumn(catalogue, type, "pointsB", [](const auto& model)
                       { return exportColumn(model->template table<SuperelementLocationTable>().pointsBColumn()); });
    }
    {
        using model::SuperelementMirrorPlaneTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementMirrorPlaneTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementMirrorPlaneTable>().superelementIdColumn()); });
        registerColumn(catalogue, type, "points", [](const auto& model)
                       { return exportColumn(model->template table<SuperelementMirrorPlaneTable>().pointsColumn()); });
    }
    {
        using model::SuperelementGeneralizedPointCountTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementGeneralizedPointCountTable>();
        registerColumn(catalogue, type, "superelementId",
                       [](const auto& model)
                       {
                           return exportColumn(
                               model->template table<SuperelementGeneralizedPointCountTable>().superelementIdColumn());
                       });
        registerColumn(
            catalogue, type, "count", [](const auto& model)
            { return exportColumn(model->template table<SuperelementGeneralizedPointCountTable>().countColumn()); });
    }
    {
        using model::SuperelementCopySequenceTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementCopySequenceTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementCopySequenceTable>().superelementIdColumn()); });
    }
    {
        using model::SuperelementGeneralizedDofSetTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementGeneralizedDofSetTable>();
        registerColumn(
            catalogue, type, "superelementId",
            [](const auto& model)
            {
                return exportColumn(model->template table<SuperelementGeneralizedDofSetTable>().superelementIdColumn());
            });
    }
    {
        using model::SuperelementGeneralizedDofSetListTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementGeneralizedDofSetListTable>();
        registerColumn(catalogue, type, "superelementId",
                       [](const auto& model)
                       {
                           return exportColumn(
                               model->template table<SuperelementGeneralizedDofSetListTable>().superelementIdColumn());
                       });
    }
    {
        using model::SuperelementInteriorNodesTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementInteriorNodesTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementInteriorNodesTable>().superelementIdColumn()); });
    }
    {
        using model::SuperelementSupportTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementSupportTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementSupportTable>().superelementIdColumn()); });
    }
    {
        using model::SuperelementTreeTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementTreeTable>();
        registerColumn(catalogue, type, "superelementId", [](const auto& model)
                       { return exportColumn(model->template table<SuperelementTreeTable>().superelementIdColumn()); });
    }
    {
        using model::SuperelementUserDofSetTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementUserDofSetTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementUserDofSetTable>().superelementIdColumn()); });
        registerColumn(
            catalogue, type, "setName", [](const auto& model)
            { return exportTextColumn(model->template table<SuperelementUserDofSetTable>().setNameColumn()); });
    }
    {
        using model::SuperelementUserDofSetListTable;
        const std::uint16_t type = model::typeIndexOf<SuperelementUserDofSetListTable>();
        registerColumn(
            catalogue, type, "superelementId", [](const auto& model)
            { return exportColumn(model->template table<SuperelementUserDofSetListTable>().superelementIdColumn()); });
        registerColumn(
            catalogue, type, "setName", [](const auto& model)
            { return exportTextColumn(model->template table<SuperelementUserDofSetListTable>().setNameColumn()); });
    }
    {
        using model::AxisymConeSupportTable;
        const std::uint16_t type = model::typeIndexOf<AxisymConeSupportTable>();
        registerColumn(catalogue, type, "count", [](const auto& model)
                       { return exportColumn(model->template table<AxisymConeSupportTable>().countColumn()); });
    }
}

} // namespace oor::query::column_export
