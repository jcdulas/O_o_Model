#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace oor::model
{

// The letters of the response type of a TransferPathSetup response: D displacement, V velocity, An acceleration and,
// for the grid points of a fluid, P pressure. A type is any combination of them (DA, for one).
inline constexpr std::string_view TRANSFER_PATH_RESPONSE_LETTERS = "DVAP";

// The response type a blank responseKind<i> means: D, the displacement.
inline constexpr std::string_view TRANSFER_PATH_DEFAULT_RESPONSE = "D";

// One response of a TransferPathSetup: what is recorded (responseKind<i>) at the grid points of a set (outputSet<i>).
struct TransferPathSetupResponse
{
    std::string type{
        TRANSFER_PATH_DEFAULT_RESPONSE}; // upper case letters of TRANSFER_PATH_RESPONSE_LETTERS, resolved when blank
    base::EntityId outputSet = 0;        // a TypedIdList of the response grid points, required

    [[nodiscard]] bool operator==(const TransferPathSetupResponse&) const noexcept = default;
};

// One TransferPathSetup card: the set-up of a transfer path analysis (TPA). The analysis looks at the paths through the
// grid points of the interface (nodeSetId, a TypedIdList) and at the responses at the grid points of the response sets
// (outputSet<i>); the Case Control TransferPathSelection selects the card by its id. The format says the card is
// required to run a single-step TPA.
//
// Record: TransferPathSetup;id;nodeSetId;unit;<responses: responseKind;outputSet>
// In this library's numbering (field 1 is id): nodeSetId is field 2, unit field 3 (fields 4 to 8 are not used and must
// be blank), and the responses are pairs from field 9, four to a line: responseKind<i> in the first field of the pair,
// outputSet<i> in the second. A pair with both fields blank is padding. unit is the number of a Fortran unit for
// internal use, above zero, 24 when blank: its default is static, so it is written blank. A blank responseKind<i> is D,
// stored resolved and written blank (a static default too); an outputSet<i> is required, so there is at least one
// response.
//
// The ID is the card's own number (the format calls it SubcaseNumber in the description and id in the layout):
// IdSpace::PerCardType, category TransferPathSet, which the Case Control TransferPathSelection names. nodeSetId and the
// OUTSETs name a TypedIdList (ReferenceTarget::Set). The unit is a number of the solver, not an ID of any card.
struct TransferPathSetupCard
{
    static constexpr std::int32_t DEFAULT_UNIT = 24;

    base::EntityId id = 0;
    base::EntityId nodeSetId = 0;
    std::int32_t unit = DEFAULT_UNIT;
    std::vector<TransferPathSetupResponse> responses; // at least one

    [[nodiscard]] bool operator==(const TransferPathSetupCard&) const noexcept = default;
};

} // namespace oor::model
