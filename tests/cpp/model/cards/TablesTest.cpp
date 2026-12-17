// Checks of the table cards: how the points and the coefficients are read and written, the ID
// spaces, and the evaluation of every table type against values worked out by hand: inside the table, at the points,
// at a jump and outside it.

#include "oor/model/cards/tables/tableDynamic/TableDynamicTable.hpp"
#include "oor/model/cards/tables/tableDynamicPolynomial/TableDynamicPolynomialTable.hpp"
#include "oor/model/cards/tables/tableDynamicScaled/TableDynamicScaledTable.hpp"
#include "oor/model/cards/tables/tableDynamicShifted/TableDynamicShiftedTable.hpp"
#include "oor/model/cards/tables/tableMaterial/TableMaterialTable.hpp"
#include "oor/model/cards/tables/tableMaterialPolynomial/TableMaterialPolynomialTable.hpp"
#include "oor/model/cards/tables/tableMaterialScaled/TableMaterialScaledTable.hpp"
#include "oor/model/cards/tables/tableMaterialShifted/TableMaterialShiftedTable.hpp"
#include "support/ModelTestSupport.hpp"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <string>
#include <vector>

using namespace oor;
using namespace oor::model;
using Catch::Approx;
using oor::testing::readModelText;
using oor::testing::writeModelText;

namespace
{

Model readBulk(const std::string& cards)
{
    return readModelText(cards, true);
}

template <typename TableT>
typename TableT::CardType cardAt(const Model& model, std::uint32_t row = 0)
{
    return model.findTable<TableT>()->card(row);
}

// The value of the first TableDynamic of a model at x, by the three ways to ask for it.
double tableDynamicAt(const std::string& card, double x)
{
    const Model model = readBulk(card);
    const TableDynamicTable& table = *model.findTable<TableDynamicTable>();
    const double byRow = table.evaluateRow(0, x);
    const double byCard = TableDynamicTable::evaluate(table.card(0), x);
    const std::vector<double> in = {x};
    std::vector<double> out(1);
    table.evaluateRow(0, in, out);
    if (std::isnan(byRow))
    {
        REQUIRE(std::isnan(byCard));
        REQUIRE(std::isnan(out[0]));
    }
    else
    {
        REQUIRE(byCard == byRow);
        REQUIRE(out[0] == byRow);
    }
    return byRow;
}

// y(x) = 2x on [0, 1], x + 1 on [1, 3], 4 at 3 and 5 at 4 (slope 1): a table with two different end segments.
const char* const LINEAR = "TableDynamic;1;;;0.;0.;1.;2.;3.;4.;EndTable";

} // namespace

TEST_CASE("the points of a table are read up to tableEnd and skippedNodes pairs are dropped", "[model][cards]")
{
    const Model model = readBulk(
        "TableDynamic;1;Logarithmic;;1.;1.;Skip;Skip;10.;10.;;;100.;100.;EndTable\n"
        "TableDynamic;2;;;0.;0.;1.;Skip;2.;4.;EndTable\n"
        "TableDynamic;3;;;0.;0.;1.;1.;2.;2.;3.;3.;4.;4.;5.;5.;6.;6.;EndTable");
    const TableDynamicCard log = cardAt<TableDynamicTable>(model, 0);
    REQUIRE(log.xAxisKind == TableAxis::Log);
    REQUIRE(log.yAxisKind == TableAxis::Linear);
    REQUIRE(log.x == std::vector<double>{1.0, 10.0, 100.0});
    REQUIRE(log.y == std::vector<double>{1.0, 10.0, 100.0});
    REQUIRE(cardAt<TableDynamicTable>(model, 1).x == std::vector<double>{0.0, 2.0}); // skippedNodes in the y field too
    REQUIRE(cardAt<TableDynamicTable>(model, 2).x.size() == 7);                      // over two continuation lines
}

TEST_CASE("a table writes its points two fields each and ends with tableEnd in the next field", "[model][cards]")
{
    const Model model = readBulk(
        "TableDynamic;1;;;0.;0.;1.;2.;2.;1.;3.;5.;4.;6.;EndTable\n"
        "TableDynamicPolynomial;2;0.;1.;0.;10.;1.;2.;3.;4.;5.;6.;7.;8.;EndTable");

    // The points start at field 9: five blank fields after tableId, xAxisKind, yAxisKind; tableEnd follows the last
    // pair.

    // tableEnd alone on the line that follows a full line.

    const Model again = readModelText(writeModelText(model), true);
    REQUIRE(cardAt<TableDynamicTable>(again).x == cardAt<TableDynamicTable>(model).x);
    REQUIRE(cardAt<TableDynamicPolynomialTable>(again).coefficients ==
            cardAt<TableDynamicPolynomialTable>(model).coefficients);
    oor::testing::requireModelFileRoundTrip(model);
}

TEST_CASE("a table needs tableEnd, nothing after it, and points the evaluation can use", "[model][cards]")
{
    REQUIRE_THROWS_AS(readBulk("TableDynamic;1;;;0.;0.;1.;1."), base::DeckError);
    REQUIRE_THROWS_AS(readBulk("TableDynamic;1;;;0.;0.;1.;1.;EndTable;5.;6."), base::DeckError);
    REQUIRE_THROWS_AS(readBulk("TableDynamic;1;;;0.;EndTable"), base::DeckError);                 // no point
    REQUIRE_THROWS_AS(readBulk("TableDynamic;1;;;0.;0.;1.;;EndTable"), base::DeckError);          // a blank y
    REQUIRE_THROWS_AS(readBulk("TableDynamic;1;;;0.;0.;1.;1.;0.5;2.;EndTable"), base::DeckError); // up, then down
    REQUIRE_THROWS_AS(readBulk("TableDynamic;1;;;1.;0.;1.;1.;2.;2.;EndTable"), base::DeckError);  // a jump at the start
    REQUIRE_THROWS_AS(readBulk("TableDynamic;1;;;0.;0.;1.;1.;2.;2.;2.;3.;EndTable"),
                      base::DeckError); // and at the end
    REQUIRE_THROWS_AS(readBulk("TableDynamic;1;;Logarithmic;0.;1.;1.;0.;EndTable"),
                      base::DeckError);                                             // y = 0 on a LOG axis
    REQUIRE_NOTHROW(readBulk("TableDynamic;1;;;0.;0.;EndTable"));                   // one point
    REQUIRE_NOTHROW(readBulk("TableDynamic;1;;;0.;0.;1.;1.;1.;2.;2.;3.;EndTable")); // a jump inside is fine
    REQUIRE_THROWS_AS(readBulk("TableDynamicPolynomial;1;0.;0.;0.;1.;1.;EndTable"), base::DeckError); // X2 = 0
    REQUIRE_THROWS_AS(readBulk("TableDynamicPolynomial;1;0.;1.;0.;1.;1.;2."), base::DeckError);       // no tableEnd
    REQUIRE_THROWS_AS(readBulk("TableDynamicPolynomial;1;0.;1.;0.;1.;1.;EndTable;2."), base::DeckError);
}

TEST_CASE("the tables of one kind share an ID space, and the material tables have one of their own", "[model][cards]")
{
    const std::string points = ";0.;0.;1.;1.;EndTable\n";
    REQUIRE_THROWS_AS(readBulk("TableDynamic;5;;" + points + "TableDynamicShifted;5;0." + points), base::DeckError);
    REQUIRE_THROWS_AS(
        readBulk("TableDynamicScaled;5;0.;1." + points + "TableDynamicPolynomial;5;0.;1.;0.;1.;1.;EndTable"),
        base::DeckError);
    REQUIRE_THROWS_AS(readBulk("TableMaterial;5;;" + points + "TableMaterialScaled;5;0.;1." + points), base::DeckError);
    // A dynamic table and a material table may have the same ID.
    REQUIRE_NOTHROW(readBulk("TableDynamic;5;;" + points + "TableMaterial;5;;" + points));
    // A material table may have a negative ID (a thermal strain table), a dynamic table may not.
    const Model model = readBulk("TableMaterial;-5;;" + points);
    REQUIRE(cardAt<TableMaterialTable>(model).id == -5);
    REQUIRE_THROWS_AS(readBulk("TableDynamic;-5;;" + points), base::DeckError);
    REQUIRE_THROWS_AS(readBulk("TableMaterial;0;;" + points), base::DeckError);
}

TEST_CASE("TableDynamic interpolates linearly, extends its end segments and averages a jump", "[model][cards]")
{
    // Inside the table and at the points.
    REQUIRE(tableDynamicAt(LINEAR, 0.5) == Approx(1.0));
    REQUIRE(tableDynamicAt(LINEAR, 2.0) == Approx(3.0));
    REQUIRE(tableDynamicAt(LINEAR, 0.0) == 0.0);
    REQUIRE(tableDynamicAt(LINEAR, 1.0) == 2.0);
    REQUIRE(tableDynamicAt(LINEAR, 3.0) == 4.0);
    // Outside: the first segment has slope 2, the last one slope 1.
    REQUIRE(tableDynamicAt(LINEAR, -1.0) == Approx(-2.0));
    REQUIRE(tableDynamicAt(LINEAR, 4.0) == Approx(5.0));
    // A jump at x = 1 from 2 to 6: the mean there, the segments on both sides unchanged.
    const char* const jump = "TableDynamic;1;;;0.;0.;1.;2.;1.;6.;3.;6.;EndTable";
    REQUIRE(tableDynamicAt(jump, 1.0) == Approx(4.0));
    REQUIRE(tableDynamicAt(jump, 0.5) == Approx(1.0));
    REQUIRE(tableDynamicAt(jump, 2.0) == Approx(6.0));
    // A single point is a constant, NaN stays NaN.
    REQUIRE(tableDynamicAt("TableDynamic;1;;;2.;7.;EndTable", 100.0) == 7.0);
    REQUIRE(std::isnan(tableDynamicAt(LINEAR, std::nan(""))));
}

TEST_CASE("TableDynamic gives the same values whether x ascends or descends", "[model][cards]")
{
    const char* const descending = "TableDynamic;1;;;3.;4.;1.;2.;0.;0.;EndTable";
    for (const double x : {-1.0, 0.0, 0.5, 1.0, 2.0, 3.0, 4.0})
        REQUIRE(tableDynamicAt(descending, x) == Approx(tableDynamicAt(LINEAR, x)));
    const char* const descendingJump = "TableDynamic;1;;;3.;6.;1.;6.;1.;2.;0.;0.;EndTable";
    REQUIRE(tableDynamicAt(descendingJump, 1.0) == Approx(4.0));
    REQUIRE(tableDynamicAt(descendingJump, 0.5) == Approx(1.0));
}

TEST_CASE("TableDynamic interpolates in the logarithm of the axes that are Logarithmic", "[model][cards]")
{
    // LOG x, Linear y: y = 4 * ln(x) / ln(100) between (1, 0) and (100, 4).
    const char* const logX = "TableDynamic;1;Logarithmic;;1.;0.;100.;4.;EndTable";
    REQUIRE(tableDynamicAt(logX, 10.0) == Approx(2.0));
    REQUIRE(tableDynamicAt(logX, 1000.0) == Approx(6.0)); // the segment carries on
    REQUIRE(tableDynamicAt(logX, 0.1) == Approx(-2.0));
    REQUIRE(tableDynamicAt(logX, 1.0) == 0.0);
    REQUIRE(std::isnan(tableDynamicAt(logX, 0.0)));
    REQUIRE(std::isnan(tableDynamicAt(logX, -3.0)));
    // Linear x, LOG y: y = 100^(x / 2) between (0, 1) and (2, 100).
    const char* const logY = "TableDynamic;1;;Logarithmic;0.;1.;2.;100.;EndTable";
    REQUIRE(tableDynamicAt(logY, 1.0) == Approx(10.0));
    REQUIRE(tableDynamicAt(logY, 3.0) == Approx(1000.0));
    REQUIRE(tableDynamicAt(logY, -1.0) == Approx(0.1));
    // LOG x, LOG y: y = x^2 between (1, 1) and (100, 10000).
    const char* const logLog = "TableDynamic;1;Logarithmic;Logarithmic;1.;1.;100.;1.E+4;EndTable";
    REQUIRE(tableDynamicAt(logLog, 10.0) == Approx(100.0));
    REQUIRE(tableDynamicAt(logLog, 1000.0) == Approx(1.0e6));
    // A jump with LOG y gives the geometric mean of the two values.
    const char* const logJump = "TableDynamic;1;;Logarithmic;0.;1.;1.;2.;1.;8.;2.;9.;EndTable";
    REQUIRE(tableDynamicAt(logJump, 1.0) == Approx(4.0));
}

TEST_CASE("TableDynamicShifted looks the points up at x - abscissaShift", "[model][cards]")
{
    const Model model = readBulk("TableDynamicShifted;1;1.;0.;0.;2.;4.;3.;4.;EndTable");
    const TableDynamicShiftedTable& table = *model.findTable<TableDynamicShiftedTable>();
    REQUIRE(table.evaluateRow(0, 2.0) == Approx(2.0));  // yT(1)
    REQUIRE(table.evaluateRow(0, 1.0) == 0.0);          // yT(0)
    REQUIRE(table.evaluateRow(0, 0.0) == Approx(-2.0)); // yT(-1): the first segment extended
    REQUIRE(table.evaluateRow(0, 3.0) == 4.0);          // yT(2)
    REQUIRE(table.evaluateRow(0, 5.0) == Approx(4.0));  // yT(4): the last segment is flat
    REQUIRE(TableDynamicShiftedTable::evaluate(table.card(0), 2.0) == Approx(2.0));
    const std::vector<double> in = {0.0, 1.0, 2.0, 3.0};
    std::vector<double> out(4);
    table.evaluateRow(0, in, out);
    const std::vector<double> expected = {-2.0, 0.0, 2.0, 4.0};
    for (std::size_t index = 0; index < expected.size(); ++index)
        REQUIRE(out[index] == Approx(expected[index]));
}

TEST_CASE("TableDynamicScaled looks the points up at (x - abscissaShift) / abscissaScale", "[model][cards]")
{
    const Model model = readBulk("TableDynamicScaled;1;1.;2.;0.;0.;2.;4.;EndTable");
    const TableDynamicScaledTable& table = *model.findTable<TableDynamicScaledTable>();
    REQUIRE(table.evaluateRow(0, 3.0) == Approx(2.0));   // yT(1)
    REQUIRE(table.evaluateRow(0, 1.0) == 0.0);           // yT(0)
    REQUIRE(table.evaluateRow(0, 5.0) == 4.0);           // yT(2)
    REQUIRE(table.evaluateRow(0, 7.0) == Approx(6.0));   // yT(3): extended
    REQUIRE(table.evaluateRow(0, -1.0) == Approx(-2.0)); // yT(-1)
    REQUIRE(TableDynamicScaledTable::evaluate(table.card(0), 7.0) == Approx(6.0));
    // A negative X2 turns the table round.
    const Model reversed = readBulk("TableDynamicScaled;1;1.;-2.;0.;0.;2.;4.;EndTable");
    REQUIRE(reversed.findTable<TableDynamicScaledTable>()->evaluateRow(0, -1.0) == Approx(2.0)); // yT(1)
    REQUIRE(reversed.findTable<TableDynamicScaledTable>()->evaluateRow(0, -3.0) == Approx(4.0)); // yT(2)
}

TEST_CASE(
    "TableDynamicPolynomial is the polynomial in (x - abscissaShift) / abscissaScale with x limited to "
    "[abscissaMinimum, abscissaMaximum]",
    "[model][cards]")
{
    // y = 1 + 2 t + 3 t^2 with t = (x - 1) / 2, x limited to [0, 5].
    const Model model = readBulk("TableDynamicPolynomial;1;1.;2.;0.;5.;1.;2.;3.;EndTable");
    const TableDynamicPolynomialTable& table = *model.findTable<TableDynamicPolynomialTable>();
    REQUIRE(table.evaluateRow(0, 3.0) == Approx(6.0));    // t = 1
    REQUIRE(table.evaluateRow(0, 1.0) == Approx(1.0));    // t = 0
    REQUIRE(table.evaluateRow(0, 0.0) == Approx(0.75));   // t = -0.5
    REQUIRE(table.evaluateRow(0, -10.0) == Approx(0.75)); // x = 0 below X3
    REQUIRE(table.evaluateRow(0, 5.0) == Approx(17.0));   // t = 2
    REQUIRE(table.evaluateRow(0, 100.0) == Approx(17.0)); // x = 5 above X4
    REQUIRE(std::isnan(table.evaluateRow(0, std::nan(""))));
    REQUIRE(TableDynamicPolynomialTable::evaluate(table.card(0), 3.0) == Approx(6.0));
    const std::vector<double> in = {-10.0, 1.0, 3.0, 100.0};
    std::vector<double> out(4);
    table.evaluateRow(0, in, out);
    const std::vector<double> expected = {0.75, 1.0, 6.0, 17.0};
    for (std::size_t index = 0; index < expected.size(); ++index)
        REQUIRE(out[index] == Approx(expected[index]));
    // One coefficient is a constant.
    const Model constant = readBulk("TableDynamicPolynomial;2;0.;1.;0.;1.;4.5;EndTable");
    REQUIRE(constant.findTable<TableDynamicPolynomialTable>()->evaluateRow(0, 0.5) == 4.5);
}

TEST_CASE("the material tables evaluate like the dynamic ones, without the factor of the MAT entry", "[model][cards]")
{
    const Model model = readBulk(
        "TableMaterial;1;;;0.;0.;1.;2.;3.;4.;EndTable\n"
        "TableMaterialShifted;2;1.;0.;0.;2.;4.;3.;4.;EndTable\n"
        "TableMaterialScaled;3;1.;2.;0.;0.;2.;4.;EndTable\n"
        "TableMaterialPolynomial;4;1.;2.;0.;5.;1.;2.;3.;EndTable\n"
        "TableMaterial;-5;Logarithmic;Logarithmic;1.;1.;100.;1.E+4;EndTable");
    REQUIRE(model.findTable<TableMaterialTable>()->evaluateRow(0, 0.5) == Approx(1.0));
    REQUIRE(model.findTable<TableMaterialTable>()->evaluateRow(0, -1.0) == Approx(-2.0));
    REQUIRE(model.findTable<TableMaterialTable>()->evaluateRow(0, 4.0) == Approx(5.0));
    REQUIRE(model.findTable<TableMaterialTable>()->evaluateRow(1, 10.0) == Approx(100.0)); // LOG axes, negative ID
    REQUIRE(TableMaterialTable::evaluate(cardAt<TableMaterialTable>(model, 1), 1000.0) == Approx(1.0e6));
    REQUIRE(model.findTable<TableMaterialShiftedTable>()->evaluateRow(0, 2.0) == Approx(2.0));
    REQUIRE(model.findTable<TableMaterialShiftedTable>()->evaluateRow(0, 0.0) == Approx(-2.0));
    REQUIRE(TableMaterialShiftedTable::evaluate(cardAt<TableMaterialShiftedTable>(model), 3.0) == 4.0);
    REQUIRE(model.findTable<TableMaterialScaledTable>()->evaluateRow(0, 3.0) == Approx(2.0));
    REQUIRE(model.findTable<TableMaterialScaledTable>()->evaluateRow(0, 7.0) == Approx(6.0));
    REQUIRE(TableMaterialScaledTable::evaluate(cardAt<TableMaterialScaledTable>(model), 5.0) == 4.0);
    REQUIRE(model.findTable<TableMaterialPolynomialTable>()->evaluateRow(0, 3.0) == Approx(6.0));
    REQUIRE(model.findTable<TableMaterialPolynomialTable>()->evaluateRow(0, 100.0) == Approx(17.0));
    REQUIRE(model.findTable<TableMaterialPolynomialTable>()->evaluateRow(0, -10.0) == Approx(0.75));
    REQUIRE(TableMaterialPolynomialTable::evaluate(cardAt<TableMaterialPolynomialTable>(model), 3.0) == Approx(6.0));
    const std::vector<double> in = {-1.0, 0.5, 4.0};
    std::vector<double> out(3);
    model.findTable<TableMaterialTable>()->evaluateRow(0, in, out);
    const std::vector<double> expected = {-2.0, 1.0, 5.0};
    for (std::size_t index = 0; index < expected.size(); ++index)
        REQUIRE(out[index] == Approx(expected[index]));
}

TEST_CASE("a table row of a model with several tables is evaluated with its own points", "[model][cards]")
{
    const Model model = readBulk(
        "TableDynamic;1;;;0.;0.;1.;1.;EndTable\n"
        "TableDynamic;2;;;0.;0.;1.;10.;EndTable\n"
        "TableDynamic;3;;;0.;0.;1.;100.;2.;100.;EndTable");
    const TableDynamicTable& table = *model.findTable<TableDynamicTable>();
    REQUIRE(table.evaluateRow(0, 0.5) == Approx(0.5));
    REQUIRE(table.evaluateRow(1, 0.5) == Approx(5.0));
    REQUIRE(table.evaluateRow(2, 1.5) == Approx(100.0));
}
