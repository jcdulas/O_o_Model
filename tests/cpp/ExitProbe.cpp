#include "ExitProbe.hpp"

#include "oor/api/CardEdits.hpp"
#include "oor/api/Queries.hpp"

int oorExitProbeRowCount()
{
    using namespace oor;
    const auto deck = api::Deck::createModel();
    api::CardInput node;
    node.type = "Node";
    node.fields.push_back({model::FieldValue::Kind::Integer, 17, 0, {}});
    (void)api::insertCard(*deck, node);
    deck->applyDefaults();
    // runQuery starts the workers that every call shares; they are still there when the process ends.
    const auto nodes = api::runQuery("nodesTable", deck, nullptr, {});
    return static_cast<int>(nodes->rowCount());
}
