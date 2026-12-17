#pragma once

namespace oor::model
{

// One EchoOffMarker card: marks the point of the Bulk Data from which the printed echo of the input file is
// deactivated. It has no field.
//
// Record: EchoOffMarker
// The entry may also be used in the Executive Control and the Case Control sections, which keep their own handling of
// it (the Case Control command BulkEcho); this card is the Bulk Data entry. The companion entry is EchoOnMarker. It is
// [model] or [model;SuperelementPart;n] dependent: its last use carries over between the [model] and
// [model;SuperelementPart] lines, so an EchoOffMarker is meaningful inside a part, where it is kept in its place like
// any other card. The card is typed so that it round trips in place and is not an unknown card in strict mode; a field
// after the name is refused.
struct EchoOffMarkerCard
{
    [[nodiscard]] bool operator==(const EchoOffMarkerCard&) const noexcept = default;
};

} // namespace oor::model
