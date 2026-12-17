#include "oor/api/CardEdits.hpp"
#include "oor/api/CardTables.hpp"
#include "oor/model/core/Model.hpp"
#include "oor/query/QueryErrors.hpp"
#include "support/ModelTestSupport.hpp"

#include <catch2/catch_test_macros.hpp>

#include <optional>
#include <string>
#include <utility>
#include <vector>

// A refused word is reported with the words the reader takes: each of them, written in its place, is accepted.

using namespace oor;
using oor::testing::readModelText;

namespace
{

// A record with "%" where the word goes, and the words its message must name.
struct WordField
{
    std::string record;
    std::vector<std::string> words;
};

std::string withWord(const std::string& record, const std::string& word)
{
    std::string text = record;
    text.replace(text.find('%'), 1, word);
    return text;
}

} // namespace

TEST_CASE("the message of a refused word names words that are accepted", "[model][cards]")
{
    const std::vector<WordField> fields{
        {"CompProp;1;;;;%;;;;10;0.25;0.",
         {"Hill", "Hoffman", "TsaiWu", "StrainTheory", "HashinCriterion", "HashinTape", "HashinFabricFailure"}},
        {"CompProp;1;;;;;;;%;10;0.25;0.",
         {"Symmetry", "MembraneOnly", "BendingOnly", "SmearedLaminate", "SandwichCore"}},
        {"CompProp;1;;;;;;;;10;0.25;0.;%", {"Yes", "No"}},
        {"BeamDistributedLoad;1;1;%;FractionalLength;0.;1.;1.;1.",
         {"ForceX", "ForceY", "ForceZ", "ForceXAlongLength", "ForceYAlongLength", "ForceZAlongLength", "MomentX",
          "MomentY", "MomentZ", "MomentXAlongLength", "MomentYAlongLength", "MomentZAlongLength"}},
        {"BeamDistributedLoad;1;1;ForceY;%;0.;1.;1.;1.",
         {"ActualLength", "FractionalLength", "ProjectedLength", "FractionalProjectedLength"}},
        {"SolidProp;1;1;;;;;%", {"SolidMechanics", "PressureFluid", "FreeFluid", "Poroelastic", "SolidShell"}},
        {"WeldProp;1;1;0.2;%", {"On", "Off"}},
    };
    for (const WordField& field : fields)
    {
        const std::string refused = withWord(field.record, "Unheard");
        INFO(refused);
        const model::Model tolerant = readModelText(refused, false);
        const auto error = tolerant.diagnostics().firstError();
        REQUIRE(error.has_value());
        INFO(error->message);
        for (const std::string& word : field.words)
        {
            INFO(word);
            CHECK(error->message.find(word) != std::string::npos);
            const std::string accepted = withWord(field.record, word);
            const model::Model read = readModelText(accepted, false);
            const auto problem = read.diagnostics().firstError();
            INFO((problem ? problem->message : std::string()));
            CHECK(!problem.has_value());
        }
    }
}

TEST_CASE("the forms of a record give its fields in the order a model file writes them", "[api]")
{
    const std::vector<api::CardRecordForm> material = api::cardRecordForms("IsoMat");
    REQUIRE(material.size() == 1);
    CHECK(material[0].name.empty());
    REQUIRE(material[0].fields.size() > 4);
    CHECK(std::vector<std::string>(material[0].fields.begin(), material[0].fields.begin() + 4) ==
          std::vector<std::string>{"id", "youngsModulus", "shearModulus", "poissonRatio"});

    const std::vector<api::CardRecordForm> beam = api::cardRecordForms("BeamProp");
    REQUIRE(beam.size() == 2);
    for (const api::CardRecordForm& form : beam)
    {
        REQUIRE(form.fields.size() >= 8);
        CHECK(std::vector<std::string>(form.fields.begin(), form.fields.begin() + 8) ==
              std::vector<std::string>{"id", "matId", "area", "bendingInertia1", "bendingInertia2", "productInertia12",
                                       "torsionConstant", "nonStructMass"});
        CHECK(!form.sections.empty());
    }

    // The plies of a laminate are repeated after its fixed fields.
    const std::vector<api::CardRecordForm> laminate = api::cardRecordForms("CompProp");
    REQUIRE(laminate.size() == 1);
    REQUIRE(laminate[0].repeated.size() == 1);
    CHECK(laminate[0].repeated[0].size() == 4);
    CHECK(laminate[0].groups[0].count == api::CardRecordCount::ToTheEnd);

    CHECK_THROWS_AS(api::cardRecordForms("NoSuchCard"), query::QueryError);
}

TEST_CASE("the forms of a record say where it writes a number of entries", "[api]")
{
    // RigidInterpolation;5;5;123456;1;1.;123;4;1;2;3;4: one term, its weight and components, four grid points.
    const std::vector<api::CardRecordForm> average = api::cardRecordForms("RigidInterpolation");
    REQUIRE(average.size() == 1);
    REQUIRE(average[0].groups.size() == 1);
    const api::CardRecordGroup& terms = average[0].groups[0];
    CHECK(terms.name == "terms");
    CHECK(terms.fields == std::vector<std::string>{"weight", "components"});
    CHECK(terms.count == api::CardRecordCount::Given);
    CHECK(terms.listFields == std::vector<std::string>{"node"});
    REQUIRE(average[0].sectionForms.size() == 2);
    CHECK(average[0].sectionForms[0].key == "DependentDofs");
    CHECK(average[0].sectionForms[0].listFields == std::vector<std::string>{"dependentNode", "dependentComponents"});
    CHECK(average[0].sectionForms[1].fields == std::vector<std::string>{"alphaCoefficient", "referenceTemperature"});
    CHECK(average[0].sectionForms[1].listFields.empty());

    // A record written from that description is read.
    const model::Model read = readModelText(
        "RigidInterpolation;5;5;123456;2;1.;123;2;1;2;0.5;123;1;3;DependentDofs;1;1;3;"
        "ThermalExpansion;1.e-5;20.\n",
        false);
    const auto problem = read.diagnostics().firstError();
    INFO((problem ? problem->message : std::string()));
    CHECK(!problem.has_value());
}

TEST_CASE("the offset definition is that of the last ModelParams card that gives it", "[api]")
{
    const auto deck = api::Deck::createModel();
    CHECK(api::offsetDefinition(*deck) == "ElemOffsetsOnly");
    using Field = model::FieldValue;
    const auto word = [](const char* text) { return Field{Field::Kind::Text, 0, 0., text}; };
    const auto give = [&](std::vector<Field> fields)
    { api::insertCard(*deck, {"ModelParams", std::move(fields), std::nullopt, {}}); };
    give({word("ShearPanelFormulation"), word("HarderShearPanel"), word("OffsetDefinition"),
          word("LoadRecoveryOffsets")});
    CHECK(api::offsetDefinition(*deck) == "LoadRecoveryOffsets");
    give({word("OffsetDefinition"), word("ElemOffsetZ")});
    CHECK(api::offsetDefinition(*deck) == "ElemOffsetZ");
}
