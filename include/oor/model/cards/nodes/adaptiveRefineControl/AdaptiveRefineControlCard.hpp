#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// How an AdaptiveRefineControl says where its criterion applies: to every element, to one superelement or to the
// elements of one property. The enumerators are numbered in the order of ADAPTIVE_REFINE_REGION_WORDS.
enum class AdaptivityRegion : std::uint8_t
{
    All,   // All (the default): regionId is ignored
    Super, // Superelement: regionId is a superelement number
    Prop   // Property: regionId is a property ID
};

inline constexpr std::array<std::string_view, 3> ADAPTIVE_REFINE_REGION_WORDS{"All", "Superelement", "Property"};

// The repeatCount of a blank field, which is also what a blank maximumLevel takes.
inline constexpr std::int32_t ADAPTIVE_REFINE_DEFAULT_REPEAT = 6;

// One AdaptiveRefineControl card: the control of the local adaptive mesh refinement of SOL 101 and 400 for one
// criterion. The Case Control command MeshAdaptivitySelection selects the cards by ID.
//
// Record: AdaptiveRefineControl;id;repeatCount;criterionId;regionMethod;regionId;snapMethod;maximumLevel
// Fields 2 and 3 are blank in the layout and the second line holds maximumLevel alone. repeatCount is the largest
// number of analyses before the refinement stops, at least 0, and is 6 when blank. criterionId names the
// AdaptiveRefineCriterion of the criterion and has no default. regionMethod is All, Superelement or Property (All when
// blank); regionId is the superelement or the property, 0 when blank, and the format says it is ignored for All, so the
// card keeps what is written. snapMethod is 0 (new mid-side nodes in the middle of their edges) or 1 (nodes on the
// boundary are projected onto a smooth approximation of it); the format types it as any integer of 0 or more but gives
// a meaning to those two only. maximumLevel is the highest refinement level of an element, above 0, and is repeatCount
// when blank: a default that depends on another field, so it is stored resolved and always written (and a repeatCount
// of 0 with no maximumLevel gives a maximumLevel of 0, which the card refuses).
//
// regionId with Superelement is a superelement number and 0 is the residual structure, so it may be zero; with Property
// it must name a property (a property 0 does not exist), which the card requires. The text of the format gives
// repeatCount, regionId and snapMethod as positive, its drawing as zero or more (a lost sign); the drawing decides.
//
// Several AdaptiveRefineControl may have the same ID (each picks a different criterion for a different part of the
// mesh), so the ID is a set ID shared by the cards: IdSpace::Group in the category AdaptivitySet. Where they differ,
// The solver takes the largest repeatCount, snapMethod and maximumLevel of the cards of the set: a rule of the solver.
// The format puts the card in the main Bulk Data only, a rule of the deck.
struct AdaptiveRefineControlCard
{
    base::EntityId id = 0; // the set that the Case Control MeshAdaptivitySelection selects
    std::int32_t repeatCount = ADAPTIVE_REFINE_DEFAULT_REPEAT;  // at least 0
    base::EntityId criterionId = 0;                             // the AdaptiveRefineCriterion of the criterion
    AdaptivityRegion regionMethod = AdaptivityRegion::All;      // where the criterion applies
    base::EntityId regionId = 0;                                // the superelement or the property, 0 when blank
    std::int32_t snapMethod = 0;                                // 0 or 1
    std::int32_t maximumLevel = ADAPTIVE_REFINE_DEFAULT_REPEAT; // above 0; repeatCount when the deck leaves it blank
};

} // namespace oor::model
