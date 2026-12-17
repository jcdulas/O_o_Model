// The stored columns of the cards of the family "coordinate_systems", for the query engine (ColumnExport.hpp).
// One block a card type: its type index, then a getter a column.

#include "oor/base/text/TextUtilities.hpp"
#include "oor/model/cards/coordinate_systems/cylindricalFrameByNodes/CylindricalFrameByNodesTable.hpp"
#include "oor/model/cards/coordinate_systems/cylindricalFrameByPoints/CylindricalFrameByPointsTable.hpp"
#include "oor/model/cards/coordinate_systems/generalFrame/GeneralFrameTable.hpp"
#include "oor/model/cards/coordinate_systems/rectFrameByNodes/RectFrameByNodesTable.hpp"
#include "oor/model/cards/coordinate_systems/rectFrameByPoints/RectFrameByPointsTable.hpp"
#include "oor/model/cards/coordinate_systems/rectFrameMoving/RectFrameMovingTable.hpp"
#include "oor/model/cards/coordinate_systems/sphericalFrameByNodes/SphericalFrameByNodesTable.hpp"
#include "oor/model/cards/coordinate_systems/sphericalFrameByPoints/SphericalFrameByPointsTable.hpp"
#include "oor/query/providers/ColumnExport.hpp"

namespace oor::query::column_export
{

void registerCoordinateSystemsColumns(StoredColumnCatalogue& catalogue)
{
    {
        using model::CylindricalFrameByNodesTable;
        const std::uint16_t type = model::typeIndexOf<CylindricalFrameByNodesTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<CylindricalFrameByNodesTable>().idColumn()); });
        registerColumn(catalogue, type, "nodes", [](const auto& model)
                       { return exportColumn(model->template table<CylindricalFrameByNodesTable>().nodesColumn()); });
    }
    {
        using model::RectFrameByNodesTable;
        const std::uint16_t type = model::typeIndexOf<RectFrameByNodesTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<RectFrameByNodesTable>().idColumn()); });
        registerColumn(catalogue, type, "nodes", [](const auto& model)
                       { return exportColumn(model->template table<RectFrameByNodesTable>().nodesColumn()); });
    }
    {
        using model::SphericalFrameByNodesTable;
        const std::uint16_t type = model::typeIndexOf<SphericalFrameByNodesTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<SphericalFrameByNodesTable>().idColumn()); });
        registerColumn(catalogue, type, "nodes", [](const auto& model)
                       { return exportColumn(model->template table<SphericalFrameByNodesTable>().nodesColumn()); });
    }
    {
        using model::CylindricalFrameByPointsTable;
        const std::uint16_t type = model::typeIndexOf<CylindricalFrameByPointsTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<CylindricalFrameByPointsTable>().idColumn()); });
        registerColumn(
            catalogue, type, "referenceFrameId", [](const auto& model)
            { return exportColumn(model->template table<CylindricalFrameByPointsTable>().referenceFrameIdColumn()); });
        registerColumn(catalogue, type, "pointA", [](const auto& model)
                       { return exportColumn(model->template table<CylindricalFrameByPointsTable>().pointAColumn()); });
        registerColumn(catalogue, type, "pointB", [](const auto& model)
                       { return exportColumn(model->template table<CylindricalFrameByPointsTable>().pointBColumn()); });
        registerColumn(catalogue, type, "pointC", [](const auto& model)
                       { return exportColumn(model->template table<CylindricalFrameByPointsTable>().pointCColumn()); });
    }
    {
        using model::RectFrameByPointsTable;
        const std::uint16_t type = model::typeIndexOf<RectFrameByPointsTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<RectFrameByPointsTable>().idColumn()); });
        registerColumn(
            catalogue, type, "referenceFrameId", [](const auto& model)
            { return exportColumn(model->template table<RectFrameByPointsTable>().referenceFrameIdColumn()); });
        registerColumn(catalogue, type, "pointA", [](const auto& model)
                       { return exportColumn(model->template table<RectFrameByPointsTable>().pointAColumn()); });
        registerColumn(catalogue, type, "pointB", [](const auto& model)
                       { return exportColumn(model->template table<RectFrameByPointsTable>().pointBColumn()); });
        registerColumn(catalogue, type, "pointC", [](const auto& model)
                       { return exportColumn(model->template table<RectFrameByPointsTable>().pointCColumn()); });
    }
    {
        using model::SphericalFrameByPointsTable;
        const std::uint16_t type = model::typeIndexOf<SphericalFrameByPointsTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<SphericalFrameByPointsTable>().idColumn()); });
        registerColumn(
            catalogue, type, "referenceFrameId", [](const auto& model)
            { return exportColumn(model->template table<SphericalFrameByPointsTable>().referenceFrameIdColumn()); });
        registerColumn(catalogue, type, "pointA", [](const auto& model)
                       { return exportColumn(model->template table<SphericalFrameByPointsTable>().pointAColumn()); });
        registerColumn(catalogue, type, "pointB", [](const auto& model)
                       { return exportColumn(model->template table<SphericalFrameByPointsTable>().pointBColumn()); });
        registerColumn(catalogue, type, "pointC", [](const auto& model)
                       { return exportColumn(model->template table<SphericalFrameByPointsTable>().pointCColumn()); });
    }
    {
        using model::GeneralFrameTable;
        const std::uint16_t type = model::typeIndexOf<GeneralFrameTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<GeneralFrameTable>().idColumn()); });
        registerColumn(catalogue, type, "methodName", [](const auto& model)
                       { return exportTextColumn(model->template table<GeneralFrameTable>().methodNameColumn()); });
        registerColumn(catalogue, type, "matrixForm", [](const auto& model)
                       { return exportTextColumn(model->template table<GeneralFrameTable>().matrixFormColumn()); });
        registerColumn(catalogue, type, "angleFunctionIds", [](const auto& model)
                       { return exportColumn(model->template table<GeneralFrameTable>().angleFunctionIdsColumn()); });
        registerColumn(catalogue, type, "referenceFrameId", [](const auto& model)
                       { return exportColumn(model->template table<GeneralFrameTable>().referenceFrameIdColumn()); });
    }
    {
        using model::RectFrameMovingTable;
        const std::uint16_t type = model::typeIndexOf<RectFrameMovingTable>();
        registerColumn(catalogue, type, "id", [](const auto& model)
                       { return exportColumn(model->template table<RectFrameMovingTable>().idColumn()); });
        registerColumn(catalogue, type, "nodes", [](const auto& model)
                       { return exportColumn(model->template table<RectFrameMovingTable>().nodesColumn()); });
    }
}

} // namespace oor::query::column_export
