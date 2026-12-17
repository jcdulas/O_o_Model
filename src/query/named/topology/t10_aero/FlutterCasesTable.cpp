#include "AeroQuerySupport.hpp"
#include "oor/model/cards/aero/aeroFlutter/AeroFlutterTable.hpp"
#include "oor/model/cards/aero/aeroFlutterFactors/AeroFlutterFactorsTable.hpp"
#include "oor/model/cards/aero/aeroMachFreqPairs/AeroMachFreqPairsTable.hpp"
#include "oor/model/cards/aero/aeroMachFreqTable/AeroMachFreqTableTable.hpp"
#include "oor/query/QueryErrors.hpp"
#include "oor/query/named/TableBuilder.hpp"
#include "oor/query/named/common/CardList.hpp"
#include "oor/query/named/topology/t10_aero/AeroQueries.hpp"

#include <algorithm>
#include <array>
#include <map>
#include <optional>

namespace oor::query
{

namespace
{

// The numbers of the AeroFlutterFactors card with this id (the Through form expanded); an empty list when no
// AeroFlutterFactors has it.
std::vector<double> factorsOf(const model::Model& model, base::EntityId sid)
{
    const auto* table = model.findTable<model::AeroFlutterFactorsTable>();
    if (table == nullptr)
        return {};
    const std::optional<model::CardLocation> found =
        model.locateInType(model::typeIndexOf<model::AeroFlutterFactorsTable>(), sid);
    return found ? model::aeroFlutterFactorsValues(table->card(found->row)) : std::vector<double>();
}

// aeroFlutterCasesTable: the AeroFlutter cards with the numbers their AeroFlutterFactors lists hold (detail "cases"),
// or the pairs of Mach number and reduced frequency of the AeroMachFreqTable and AeroMachFreqPairs cards (detail
// "machFrequency").
class FlutterCasesTableQuery final : public QueryBase
{
public:
    FlutterCasesTableQuery() : QueryBase(makeInfo()) {}

    [[nodiscard]] std::shared_ptr<const QueryTable> run(const QueryRun& run) const override
    {
        const std::string detail = run.arguments.textOr("detail", "cases");
        if (detail != "cases" && detail != "machFrequency")
            throw QueryError("detail is \"cases\" or \"machFrequency\", not '" + detail + "'");
        return detail == "cases" ? cases(run) : pairs(*run.model);
    }

private:
    [[nodiscard]] std::shared_ptr<const QueryTable> cases(const QueryRun& run) const
    {
        const model::Model& model = *run.model;
        const std::optional<std::vector<std::int64_t>> wanted = sortedIds(run.arguments.ids("setIds"));
        std::vector<model::AeroFlutterCard> cards = aero::cardsOf<model::AeroFlutterTable>(model);
        std::ranges::stable_sort(cards, {}, &model::AeroFlutterCard::id);
        if (wanted)
        {
            std::erase_if(cards, [&](const model::AeroFlutterCard& card)
                          { return !std::binary_search(wanted->begin(), wanted->end(), std::int64_t{card.id}); });
        }
        if (cards.empty())
            return emptyTable(info().columnsFor("cases"));

        const std::map<base::EntityId, std::vector<std::int32_t>> subcasesOf =
            aero::subcasesSelecting(model, "FlutterMethodSelection");
        const std::size_t count = cards.size();
        std::vector<std::int32_t> sid(count), rootCount(count);
        std::vector<std::uint8_t> rootCountValid(count);
        std::vector<std::string> method(count), interpolation(count);
        std::vector<double> epsilon(count);
        std::vector<std::int64_t> subcaseOffsets{0};
        std::vector<std::int32_t> subcases;
        std::array<std::vector<std::int64_t>, 3> listOffsets{std::vector<std::int64_t>{0}, std::vector<std::int64_t>{0},
                                                             std::vector<std::int64_t>{0}};
        std::array<std::vector<double>, 3> listValues;
        for (std::size_t row = 0; row < count; ++row)
        {
            const model::AeroFlutterCard& card = cards[row];
            sid[row] = card.id;
            method[row] = model::FLUTTER_METHOD_WORDS[static_cast<std::size_t>(card.method)];
            interpolation[row] = model::FLUTTER_INTERPOLATION_WORDS[static_cast<std::size_t>(card.interpolationMethod)];
            // field 7 is the largest frequency (maxFrequency) of the sweep methods, the number of roots
            // (eigenvalueCount) of the others; a blank eigenvalueCount is the default the analysis computes
            rootCount[row] = card.eigenvalueCount;
            rootCountValid[row] = !model::isSweepMethod(card.method) && card.eigenvalueCount > 0 ? 1 : 0;
            epsilon[row] = card.epsilon;
            if (const auto found = subcasesOf.find(card.id); found != subcasesOf.end())
                subcases.insert(subcases.end(), found->second.begin(), found->second.end());
            subcaseOffsets.push_back(static_cast<std::int64_t>(subcases.size()));
            // the densities, the Mach numbers, then the reduced frequencies or the velocities
            const std::array<base::EntityId, 3> lists{card.densityFactorsId, card.machFactorsId,
                                                      card.reducedFreqFactorsId};
            for (std::size_t list = 0; list < lists.size(); ++list)
            {
                const std::vector<double> factors = factorsOf(model, lists[list]);
                listValues[list].insert(listValues[list].end(), factors.begin(), factors.end());
                listOffsets[list].push_back(static_cast<std::int64_t>(listValues[list].size()));
            }
        }
        TableBuilder builder;
        builder.int32("setId", std::move(sid));
        builder.intList("subcases", std::move(subcaseOffsets), std::move(subcases));
        builder.dictionary("method", method);
        builder.realList("densityRatios", std::move(listOffsets[0]), std::move(listValues[0]));
        builder.realList("machs", std::move(listOffsets[1]), std::move(listValues[1]));
        builder.realList("velocitiesOrFrequencies", std::move(listOffsets[2]), std::move(listValues[2]));
        builder.dictionary("interpolation", interpolation);
        builder.int32("rootCount", std::move(rootCount), std::move(rootCountValid));
        builder.real("epsilon", std::move(epsilon));
        return builder.finish();
    }

    // The pairs the aerodynamic matrices are computed at: an AeroMachFreqTable card gives every Mach number with every
    // reduced frequency of the same card (the Mach numbers in the outer loop), an AeroMachFreqPairs card gives the
    // pairs themselves.
    [[nodiscard]] std::shared_ptr<const QueryTable> pairs(const model::Model& model) const
    {
        std::vector<double> mach, frequency;
        for (const model::AeroMachFreqTableCard& card : aero::cardsOf<model::AeroMachFreqTableTable>(model))
        {
            for (const double number : card.machs)
            {
                for (const double reduced : card.frequencies)
                {
                    mach.push_back(number);
                    frequency.push_back(reduced);
                }
            }
        }
        for (const model::AeroMachFreqPairsCard& card : aero::cardsOf<model::AeroMachFreqPairsTable>(model))
        {
            for (const model::AeroMachFreqPairsPair& pair : card.pairs)
            {
                mach.push_back(pair.mach);
                frequency.push_back(pair.frequency);
            }
        }
        if (mach.empty())
            return emptyTable(info().columnsFor("machFrequency"));
        TableBuilder builder;
        builder.real("mach", std::move(mach));
        builder.real("reducedFrequency", std::move(frequency));
        return builder.finish();
    }

    static QueryInfo makeInfo()
    {
        QueryInfo info;
        info.name = "aeroFlutterCasesTable";
        info.family = "T10";
        info.description =
            "`detail=\"cases\"` (the default): the AeroFlutter cards, one row for each. `subcases` are the subcases "
            "whose "
            "Case Control FlutterMethodSelection selects the card. The three lists are the numbers of the "
            "AeroFlutterFactors cards it "
            "names (the "
            "Through form expanded by the formula of the format; empty when the AeroFlutterFactors is missing): "
            "the density "
            "ratios, the "
            "Mach numbers, and the reduced frequencies (the K methods) or the velocities (the PK methods). `rootCount` "
            "is "
            "eigenvalueCount, null when blank and for the sweep methods (PkMethodSweep, PkMethodNoLoopSweep), whose "
            "field 7 is maxFrequency. "
            "`detail=\"machFrequency\"`: the pairs of Mach number and reduced frequency of the AeroMachFreqTable "
            "cards (every "
            "Mach number of a card with every frequency of the same card, the Mach numbers in the outer loop) and then "
            "of the AeroMachFreqPairs cards, in the order of the cards; it is not about one case, and `setIds` does "
            "not apply.";
        info.parameters = {parameter("setIds", ParameterKind::IdList, "None", "the AeroFlutter sets to list"),
                           parameter("detail", ParameterKind::Text, "\"cases\"", "\"cases\" or \"machFrequency\"")};
        info.detailParameter = "detail";
        info.defaultSort =
            "setId; for machFrequency, the order of the cards (AeroMachFreqTable, then "
            "AeroMachFreqPairs)";
        ColumnListBuilder caseColumns;
        caseColumns.int32("setId").intList("subcases").dictionary("method").realList("densityRatios").realList("machs");
        caseColumns.realList("velocitiesOrFrequencies").dictionary("interpolation").int32("rootCount");
        caseColumns.real("epsilon");
        info.columnSets.push_back(caseColumns.build("cases"));
        ColumnListBuilder pairColumns;
        pairColumns.real("mach").real("reducedFrequency");
        info.columnSets.push_back(pairColumns.build("machFrequency"));
        return info;
    }
};

} // namespace

void addFlutterCasesTableQuery(NamedQueryRegistry& registry)
{
    registry.add(std::make_unique<FlutterCasesTableQuery>());
}

} // namespace oor::query
