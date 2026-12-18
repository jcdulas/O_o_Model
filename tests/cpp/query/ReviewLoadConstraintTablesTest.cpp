// The tables of constraints and loads on small models: a range of a SinglePointConstrList reaches the scalar
// points that lie in it, a blank pressure2 of a BeamDistributedLoad is pressure1, and the tables of loads keep the
// sets the subcases asked for select.

#include "oor/query/named/NamedQueryRegistry.hpp"
#include "oor/query/named/common/ColumnHelpers.hpp"
#include "oor/query/operators/ExecutionContext.hpp"
#include "oor/query/table/QueryTable.hpp"
#include "support/ModelTestSupport.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

using namespace oor;
namespace q = oor::query;
using Catch::Approx;
using oor::testing::readModelText;

namespace
{

std::shared_ptr<const q::QueryTable> runNamed(const std::string& name, const std::string& modelText,
                                              const q::QueryArguments& arguments = {})
{
    const auto model = std::make_shared<model::Model>(readModelText(modelText));
    q::ExecutionContext context;
    const q::QueryRun run{model, arguments, context, nullptr, {}};
    return q::NamedQueryRegistry::instance().run(name, run);
}

// The arguments of a query asked for these subcases.
q::QueryArguments subcases(std::vector<std::int64_t> numbers)
{
    q::QueryArguments arguments;
    arguments.set("subcases", std::move(numbers));
    return arguments;
}

// A beam and a shell under a line load and a pressure in each of the sets 28 and 29, and a set 30 that only the
// combination 40 reaches. Subcase 1 selects the set 28, subcase 2 the set 29, subcase 3 the combination and subcase 4
// no load.
const std::string LOADS_BY_SUBCASE =
    "[executive]\nSolutionSequence;101\n"
    "[case]\n"
    "SubcaseStart;1\nStaticLoadSelection;28\n"
    "SubcaseStart;2\nStaticLoadSelection;29\n"
    "SubcaseStart;3\nStaticLoadSelection;40\n"
    "SubcaseStart;4\n"
    "[model]\n"
    "Node;1;;0.;0.;0.\n"
    "Node;2;;1.;0.;0.\n"
    "Node;3;;1.;1.;0.\n"
    "Node;4;;0.;1.;0.\n"
    "ShellQuad4;1;1;1;2;3;4\n"
    "Beam2;12;2;1;2;;0.;0.;1.\n"
    "BeamDistributedLoad;28;12;ForceZ;ActualLength;0.;3.;1.;3.\n"
    "BeamDistributedLoad;29;12;ForceY;ActualLength;0.;5.;1.;5.\n"
    "BeamDistributedLoad;30;12;ForceX;ActualLength;0.;7.;1.;7.\n"
    "ShellPressureLoad;28;1.5;1\n"
    "ShellPressureLoad;29;2.5;1\n"
    "ShellPressureLoad;30;3.5;1\n"
    "LoadCombination;40;1.;2.;30\n";

std::vector<std::int32_t> intsOf(const q::QueryTable& table, const std::string& name)
{
    const auto values = table.column(name).as<std::int32_t>();
    return {values.begin(), values.end()};
}

} // namespace

TEST_CASE("a range of a SinglePointConstrList reaches the scalar points in it when its components are blank",
          "[queries][constraints][review]")
{
    // set 7 constrains a range of scalar points (component 0); set 8 the components 123 of a range that holds the
    // three grid points and, by their IDs, the scalar points: a scalar point has no component 1, 2 or 3
    const auto table = runNamed("singlePointConstrTable",
                                "Node;1;;0.;0.;0.\n"
                                "Node;2;;1.;0.;0.\n"
                                "Node;3;;2.;0.;0.\n"
                                "ScalarPoint;101;102;103\n"
                                "SinglePointConstrList;7;0;101;Through;103\n"
                                "SinglePointConstrList;8;123;1;Through;200\n");
    REQUIRE(table->rowCount() == 6);
    CHECK(intsOf(*table, "setId") == std::vector<std::int32_t>{7, 7, 7, 8, 8, 8});
    CHECK(intsOf(*table, "nodeId") == std::vector<std::int32_t>{101, 102, 103, 1, 2, 3});
    const q::QueryColumn& dof = table->column("dof");
    CHECK(dof.textAt(0).empty()); // the one degree of freedom of a scalar point
    CHECK(dof.textAt(3) == "123");
}

TEST_CASE("a blank pressure2 of a BeamDistributedLoad is pressure1: a uniform load", "[queries][loads][review]")
{
    // set 28 leaves P2 blank with X2 given; set 29 gives P2 = 0, a load that falls to nothing
    const auto table = runNamed("lineLoadsTable",
                                "BeamDistributedLoad;28;12;MomentZ;ProjectedLength;0.5;1.;2.5\n"
                                "BeamDistributedLoad;29;12;ForceZ;ActualLength;0.;3.;2.;0.\n");
    REQUIRE(table->rowCount() == 2);
    CHECK(intsOf(*table, "setId") == std::vector<std::int32_t>{28, 29});
    const std::vector<double> first = q::asDoubles(table->column("p1"));
    const std::vector<double> second = q::asDoubles(table->column("p2"));
    CHECK(first[0] == Approx(1.0));
    CHECK(second[0] == Approx(1.0));
    CHECK(first[1] == Approx(3.0));
    CHECK(second[1] == Approx(0.0).margin(1.0e-15));
    CHECK_FALSE(table->column("isConcentrated").boolAt(0));
}

TEST_CASE("the tables of line loads and pressures keep the sets of the subcases asked for", "[queries][loads][review]")
{
    for (const std::string name : {"lineLoadsTable", "pressureTable"})
    {
        CAPTURE(name);
        // every set without a filter: 28, 29, 30 and the combination 40 expanded
        CHECK(intsOf(*runNamed(name, LOADS_BY_SUBCASE), "setId") == std::vector<std::int32_t>{28, 29, 30, 40});
        // one subcase: the set its StaticLoadSelection command names
        CHECK(intsOf(*runNamed(name, LOADS_BY_SUBCASE, subcases({2})), "setId") == std::vector<std::int32_t>{29});
        // two subcases in any order: their sets in increasing IDs
        CHECK(intsOf(*runNamed(name, LOADS_BY_SUBCASE, subcases({2, 1})), "setId") ==
              std::vector<std::int32_t>{28, 29});
        // a subcase without a load, and a subcase the model does not have: no row
        CHECK(runNamed(name, LOADS_BY_SUBCASE, subcases({4}))->rowCount() == 0);
        CHECK(runNamed(name, LOADS_BY_SUBCASE, subcases({9}))->rowCount() == 0);
        // setIds and subcases together: the sets of both
        q::QueryArguments both = subcases({1});
        both.set("setIds", std::vector<std::int64_t>{30});
        CHECK(intsOf(*runNamed(name, LOADS_BY_SUBCASE, both), "setId") == std::vector<std::int32_t>{28, 30});
    }
}

TEST_CASE("a subcase that selects a LoadCombination gives its loads times the factors", "[queries][loads][review]")
{
    // the combination 40 is 1 x (2 x set 30): the line load 7 and the pressure 3.5 of the set 30, twice
    const auto lines = runNamed("lineLoadsTable", LOADS_BY_SUBCASE, subcases({3}));
    REQUIRE(lines->rowCount() == 1);
    CHECK(intsOf(*lines, "setId") == std::vector<std::int32_t>{40});
    CHECK(q::asDoubles(lines->column("scale"))[0] == Approx(2.0));
    CHECK(q::asDoubles(lines->column("p1"))[0] == Approx(7.0)); // as the card gives it: the solver applies the scale
    const auto pressures = runNamed("pressureTable", LOADS_BY_SUBCASE, subcases({3}));
    REQUIRE(pressures->rowCount() == 1);
    CHECK(intsOf(*pressures, "setId") == std::vector<std::int32_t>{40});
    CHECK(q::asDoubles(pressures->column("scale"))[0] == Approx(2.0));
    CHECK(q::asDoubles(pressures->column("p1"))[0] == Approx(7.0)); // already multiplied by the scale
}
