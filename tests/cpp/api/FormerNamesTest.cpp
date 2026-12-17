#include "oor/model/core/CardRegistry.hpp"
#include "oor/model/core/Model.hpp"
#include "oor/model/format/CardLayouts.hpp"
#include "oor/model/format/FormerNames.hpp"
#include "support/ModelTestSupport.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <string_view>
#include <vector>

// The names that card types had before version 0.7.0 are read as the ones they have now.

using namespace oor;
using oor::testing::readModelText;

namespace
{

std::vector<std::string> codesOf(const model::Model& model)
{
    std::vector<std::string> codes;
    for (const base::Diagnostic& diagnostic : model.diagnostics().diagnostics())
        codes.push_back(diagnostic.code);
    return codes;
}

} // namespace

TEST_CASE("a former name is the type and the layout of the current one", "[model][names]")
{
    const model::CardRegistry& registry = model::CardRegistry::instance();
    const model::CardLayouts& layouts = *model::CardLayouts::standard();
    for (const std::string_view former :
         {"RectFrame2", "SpringDofProperty", "BushProp", "ContactTable1", "AxisymTria6"})
    {
        INFO(former);
        const std::string_view current = model::currentCardName(former);
        CHECK(current != former);
        CHECK_FALSE(model::isFormerCardName(current));
        REQUIRE(registry.typeIndexOf(current));
        CHECK(registry.typeIndexOf(former) == registry.typeIndexOf(current));
        REQUIRE(layouts.find(current) != nullptr);
        CHECK(layouts.find(former) == layouts.find(current));
    }
    CHECK(model::currentCardName("ShellQuad4") == "ShellQuad4");
    CHECK(model::currentCardName("NoSuchCard") == "NoSuchCard");
    // Every card type has its current name.
    for (std::uint16_t type = 1; type < registry.size(); ++type)
        CHECK_FALSE(model::isFormerCardName(registry.entry(type).info.name));
}

TEST_CASE("the former name of a card is read with one warning", "[model][names]")
{
    const model::Model model =
        readModelText("RectFrame2;7;;0.;0.;0.;0.;0.;1.;1.;0.;0.\nRectFrame2;8;;0.;0.;0.;0.;0.;1.;1.;0.;0.");
    const auto type = model::CardRegistry::instance().typeIndexOf("RectFrameByPoints");
    REQUIRE(model.findTable(*type) != nullptr);
    CHECK(model.findTable(*type)->rows().aliveCount() == 2);
    CHECK(codesOf(model) == std::vector<std::string>{"card.former-name"});
}

TEST_CASE("the former name of a card in a field is read as the current one, a label stays", "[model][names]")
{
    // The property a design variable changes, then a response whose label is the same as a former name.
    const model::Model model = readModelText(
        "DesignPropRelation1;1;BushProp;12;stiffness(1);;;;3;1.\n"
        "DesignRespStructural;4;BushProp;Weight");
    const std::string text = oor::testing::writeModelText(model);
    INFO(text);
    CHECK(text.find("DesignPropRelationLinear;1;BushingProp;12;") != std::string::npos);
    CHECK(text.find("DesignRespStructural;4;BushProp;Weight") != std::string::npos);
    // One warning for each of the two former names.
    CHECK(codesOf(model) == std::vector<std::string>{"card.former-name", "card.former-name"});
}

TEST_CASE("the former name of a card is the key word of a section", "[model][names]")
{
    const model::Model model = readModelText("DesignResp2;300;KSVM;;Maximum;;;;;;DesignResp1;2;101;102");
    CHECK(oor::testing::writeModelText(model).find(
              "DesignRespCombined;300;KSVM;;Maximum;;;;;;DesignRespStructural;2;101;102") != std::string::npos);
    CHECK_FALSE(model.diagnostics().hasErrors());
}

TEST_CASE("a result container has the current name of its element type", "[results][names]")
{
    CHECK(model::currentResultName("SpringDofPropertyNonlinear") == "SpringDofNonlinear");
    CHECK(model::currentResultName("AxisymTria6") == "AxisymTria6InlineMat");
    CHECK(model::currentResultName("ShellQuad4Composite") == "ShellQuad4Composite");
}
