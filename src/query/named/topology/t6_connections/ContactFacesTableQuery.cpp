#include "oor/analysis/connections/ContactSearch.hpp"
#include "oor/query/named/TableBuilder.hpp"
#include "oor/query/named/topology/t6_connections/ConnectionQueries.hpp"

#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

namespace oor::query
{

namespace
{

// contactFacesTable: the whole surface of every contact body a pair names, face by face. contactNodePairs gives the
// faces of the primary surfaces near a grid point only; a glue that integrates over both surfaces needs every face of
// each.
class ContactFacesTableQuery final : public QueryBase
{
public:
    ContactFacesTableQuery() : QueryBase(makeInfo()) {}

    [[nodiscard]] std::shared_ptr<const QueryTable> run(const QueryRun& run) const override
    {
        const auto search = analysis::ContactSearch::of(*run.model, std::nullopt, analysis::ContactRule::Components,
                                                        run.context.pool());
        // The bodies of the pairs, each once, by increasing ID.
        std::vector<const analysis::ContactBody*> bodies;
        for (const analysis::ContactPair& pair : search->pairs())
        {
            bodies.push_back(pair.secondary);
            bodies.push_back(pair.primary);
        }
        std::sort(bodies.begin(), bodies.end(),
                  [](const analysis::ContactBody* left, const analysis::ContactBody* right)
                  { return left->id != right->id ? left->id < right->id : left < right; });
        bodies.erase(std::unique(bodies.begin(), bodies.end()), bodies.end());

        std::vector<std::int32_t> body;
        std::vector<std::int32_t> element;
        std::vector<std::int64_t> faceOffsets{0};
        std::vector<std::int32_t> faceNodes;
        std::vector<std::uint8_t> isShell;
        std::vector<double> halfThickness;
        std::vector<double> offset;
        for (const analysis::ContactBody* surfaceBody : bodies)
        {
            for (const analysis::ContactFace& face : search->surfaceOf(*surfaceBody).faces())
            {
                if (!face.element)
                    continue; // a segment of a SlidelineSegments line has no surface
                body.push_back(surfaceBody->id);
                element.push_back(face.eid);
                face.appendLayout(faceNodes);
                faceOffsets.push_back(static_cast<std::int64_t>(faceNodes.size()));
                isShell.push_back(face.isShell ? 1 : 0);
                halfThickness.push_back(face.halfThickness);
                offset.push_back(face.offset);
            }
        }
        if (body.empty())
            return emptyTable(info().defaultColumns());
        TableBuilder builder;
        builder.int32("body", std::move(body));
        builder.int32("elementId", std::move(element));
        builder.intList("face", std::move(faceOffsets), std::move(faceNodes));
        builder.flag("isShell", isShell);
        builder.real("halfThickness", std::move(halfThickness));
        builder.real("offset", std::move(offset));
        return builder.finish();
    }

private:
    static QueryInfo makeInfo()
    {
        QueryInfo info;
        info.name = "contactFacesTable";
        info.family = "T6";
        info.description =
            "Contact between bodies: the surface of every contact body that a pair of contactPairsTable names, one row "
            "per face (body, elementId). A surface is made of the faces of the shells of the body and of the faces of "
            "its solids that no other solid of the body has. face gives the grid points as the primaryFace of "
            "contactNodePairs does: in the order of the element, a solid face in the order that turns its normal "
            "outward; on the face of a quadratic element the corners then the mid-side points of the edges in order, 0 "
            "for an edge with none. isShell is true for the face of a shell; halfThickness is then half its thickness "
            "and offset the distance from its grid points to its mid surface along the normal of the face (both 0 for "
            "a "
            "solid). A segment of a SlidelineSegments line and a grid point of a ContactNodeRegion have no face and "
            "give no row.";
        info.defaultSort = "body, then the elements card type by card type";
        ColumnListBuilder columns;
        columns.int32("body").int32("elementId").intList("face").flag("isShell").real("halfThickness").real("offset");
        info.columnSets.push_back(columns.build());
        return info;
    }
};

} // namespace

void addContactFacesTableQuery(NamedQueryRegistry& registry)
{
    registry.add(std::make_unique<ContactFacesTableQuery>());
}

} // namespace oor::query
